# Architecture

Flightkit x Elodin CubeSat SITL: a working software-in-the-loop harness in which **C
flight software built with Bright Ascension's HELIX Flightkit** flies the **Elodin
CubeSat physics simulation** in deterministic lockstep over UDP.

The headline demo: the simulated 3U CubeSat starts tumbling at **80 deg/s**; the
Flightkit binary reads the gyro through its normal flight-software service stack, drives
the three reaction wheels, and detumbles the spacecraft to **< 1 deg/s** — verified
automatically by `uv run python scripts/verify_run.py` and visible live in the Elodin editor.

This document is the canonical deep dive: system topology, the lockstep cycle, the wire
protocol, both codebases module-by-module, build/toolchain details, configuration,
testing, and the design decisions (including deliberate deviations from the upstream
Elodin `cube-sat` example).

---

## Table of contents

1. [System overview](#1-system-overview)
2. [Repository layout](#2-repository-layout)
3. [The lockstep cycle](#3-the-lockstep-cycle)
4. [Wire protocol](#4-wire-protocol)
5. [Simulation side (`sim/`)](#5-simulation-side-sim)
6. [Flight software side (`fsw/`)](#6-flight-software-side-fsw)
7. [Coordinate frames and units](#7-coordinate-frames-and-units)
8. [Build system and toolchain](#8-build-system-and-toolchain)
9. [Runbook](#9-runbook)
10. [Configuration reference](#10-configuration-reference)
11. [Testing and verification](#11-testing-and-verification)
12. [Design decisions and known limitations](#12-design-decisions-and-known-limitations)
13. [Future work](#13-future-work)
14. [Glossary](#14-glossary)

---

## 1. System overview

Three processes cooperate at runtime:

1. **The Elodin runtime** (`elodin editor sim/main.py` or `elodin run sim/main.py`) —
   executes the JAX physics world defined in `sim/main.py`, hosts **elodin-db** (the
   time-series telemetry store and editor bus, Impeller2 protocol on TCP `:2240`), and
   renders the editor UI when interactive.
2. **The Flightkit FSW binary**
   (`fsw/output/missions/CubeSatSitl/CubeSatSitl/Default/Default`) — a native Linux
   executable produced by `hfk mission build`. Launched and supervised by Elodin's **s10**
   process manager (`el.s10.PyRecipe.process`), so it starts/stops with the sim in both
   editor and headless modes.
3. **The bridge** is not a separate process: it is a `post_step` callback inside the sim
   plus a UDP-backed service provider inside the FSW. Each tick they exchange exactly one
   sensor packet and one actuator packet.

```mermaid
flowchart LR
  subgraph simProc ["Elodin runtime (sim/main.py)"]
    phys["six_dof physics + EGM08 gravity"]
    sens["sensor models: gyro, mag, 6x CSS"]
    mekf["MEKF (reference-only estimate)"]
    ps["post_step: SITLBridge"]
    db["elodin-db (TCP :2240)"]
  end
  subgraph fswProc ["Flightkit FSW binary (s10-managed)"]
    br["ElodinSimBridge: UDP + MAS provider"]
    adcs["AdcsController: detumble / sun-point (C)"]
  end
  editor["Elodin editor (2x2 panels)"]
  phys --> sens --> mekf --> ps
  ps -->|"UDP :9101 sensor packet (56 B)"| br
  br -->|"UDP :9102 actuator packet (32 B)"| ps
  ps -->|"write ore_sat.rw_torque_cmd (external_control)"| phys
  br <-->|"MAS read/write"| adcs
  db <--> editor
  phys --> db
```

Two properties make this a faithful SITL rather than a co-simulation approximation:

- **Lockstep**: the sim blocks on `recvfrom` until the FSW replies, and the FSW blocks on
  `recvfrom` until the sim sends. Neither side free-runs; the coupled system is
  deterministic and can run faster or slower than wall clock.
- **Flight-like I/O on the FSW side**: the ADCS controller does not know it is in a
  simulation. It reads sensors and writes actuators through Flightkit's **Memory Access
  Service (MAS)** — the same register-style service contract a real I2C/SPI bus driver
  would provide. Only the service *provider* (`ElodinSimBridge`) is simulation-specific.

## 2. Repository layout

```
flightkit/
├── ARCHITECTURE.md           # this document
├── README.md                 # quick start
├── pyproject.toml            # uv project: elodin==0.17.3, numpy, matplotlib, pytest
├── .python-version           # pins CPython 3.13 (see §8)
│
├── bridge/                   # single source of truth for the wire format
│   ├── sitl_packets.h        #   packed C structs + _Static_assert sizes
│   └── packets.py            #   mirrored Python struct formats + dataclasses
│
├── sim/                      # Elodin simulation (fork of elodin examples/cube-sat)
│   ├── main.py               #   world, physics pipeline, schematic, post_step bridge
│   ├── config.py             #   CubeSatConfig (env-var-overridable)
│   └── bridge.py             #   SITLBridge: blocking UDP step()
│
├── fsw/                      # Flightkit (hfk) workspace — the flight software
│   ├── workspace.xml         #   requires FlightkitFoundation:7.1.0, tooling 4.1.1
│   ├── library/component_types/
│   │   ├── ElodinSimBridge/  #   MAS provider backed by the UDP lockstep bridge
│   │   └── AdcsController/   #   MAS consumer: detumble -> sun-point controller
│   ├── library/deployment_types/CubeSatSitl/   # wires adcs.sensorBus -> bridge.data
│   ├── missions/CubeSatSitl/ #   Linux board / Pthreads OSAL / LinuxPthreads build
│   ├── generated/ output/ .hfk/                # tooling-owned (git-ignored)
│   └── meson.build           #   standard Flightkit workspace build template
│
├── scripts/
│   ├── install_elodin.sh     # pinned Elodin + elodin-db release-binary installers
│   ├── build_fsw.sh          # hfk workspace prepare + hfk mission build CubeSatSitl
│   └── verify_run.py         # detumble pass/fail check + rate_vs_time.png
│
├── tests/                    # pytest: packet sizes/roundtrips, frames, control laws
├── assets/                   # earth.glb, oresat-low.glb for the editor schematic
├── tutorials/                # Bright Ascension Flightkit tutorials (reference)
└── .github/workflows/ci.yml  # CI: uv sync + pytest (FSW build is local-only)
```

Run artifacts (git-ignored): `cubesat_sitl_dbNNN/` (one elodin-db per run),
`detumble_run.csv`, `rate_vs_time.png`.

## 3. The lockstep cycle

One simulation tick, end to end:

```mermaid
sequenceDiagram
    participant W as JAX world (six_dof)
    participant DB as elodin-db
    participant PS as post_step (SITLBridge)
    participant BR as ElodinSimBridge (FSW)
    participant AC as AdcsController (FSW)

    Note over W: tick N begins
    DB->>W: pull external_control values (rw_torque_cmd from tick N-1)
    W->>W: sensors | kalman_filter | external_torque | allocator | rw_effector | gravity
    W->>W: semi-implicit Euler integration
    W->>DB: commit tick N state (except external_control components)
    DB->>PS: batch read gyro, mag, sun, ang_vel_est, att_est
    PS->>BR: sendto :9101 SensorPacket{tick=N, ...}
    Note over BR,AC: AdcsController.control task: gyro MAS read unblocks here
    AC->>BR: MAS read REG_GYRO (triggers blocking recvfrom)
    AC->>AC: control law (detumble or sun-point)
    AC->>BR: MAS write REG_RW_TORQUE (triggers sendto)
    BR->>PS: sendto :9102 ActuatorPacket{tick=N, torque}
    PS->>PS: assert echoed tick == N (desync check)
    PS->>DB: write ore_sat.rw_torque_cmd
    PS->>PS: append CSV row, status print
    Note over W: tick N+1 consumes the new command
```

Key mechanics:

- **`external_control` semantics.** `ore_sat.rw_torque_cmd` is declared with
  `metadata={"external_control": "true"}`. The Elodin runtime therefore never overwrites
  it from the JAX pipeline; the latest DB value (written by `post_step`) is pulled into
  the world at the start of each tick. This gives a **one-tick actuation latency** —
  torque computed from tick N's sensors acts during tick N+1. That is intentional and
  matches how Elodin's other SITL integrations work.
- **What synchronizes whom.** The FSW's `control` task nominally runs at its configured
  period, but its *first* MAS gyro read blocks on `recvfrom` until the sim's sensor
  packet arrives. So the sim's tick rate is the true clock; the FSW task period only
  matters when packets are flowing faster than the period (the Flightkit task scheduler
  may log a "period check failed" warning when the sim runs faster than real time —
  harmless in this configuration).
- **Timeout policy.** The sim side waits `bridge_timeout_ms` (default 1000 ms) for the
  actuator reply. On timeout it logs loudly (once per ~second of sim time) and **holds
  the last received torque** rather than zeroing it, then keeps going. A reply carrying
  the wrong echoed tick raises the same path (treated as desync). Killing the FSW
  mid-run therefore produces an obvious stall-and-complain signature, not silent
  divergence.
- **Startup ordering.** `SITLBridge.start()` binds the actuator port and **drains stale
  datagrams** from any previous run before the first exchange. The FSW (started by s10
  in parallel) binds the sensor port in `ElodinSimBridge_localInit`. The first few ticks
  may time out while the FSW finishes booting; the loop self-heals because every sensor
  packet carries the current tick.

## 4. Wire protocol

Defined once in [`bridge/sitl_packets.h`](bridge/sitl_packets.h) (packed structs,
compile-time size asserts) and mirrored byte-for-byte in
[`bridge/packets.py`](bridge/packets.py) (`struct` format strings, asserted in tests).

Transport: UDP on localhost. All multi-byte fields **little-endian**. All vectors are
**spacecraft body frame, SI units**.

| Endpoint | Port | Direction | Who binds |
|---|---|---|---|
| Sensors | `9101` | sim → FSW | FSW (`ElodinSimBridge`) |
| Actuators | `9102` | FSW → sim | sim (`SITLBridge`) |

**Sensor packet — 56 bytes, Python format `<Qd3f3f3fI`:**

| Field | Type | Meaning |
|---|---|---|
| `tick` | `uint64` | monotonic sim tick (echoed back for desync detection) |
| `sim_time` | `double` | seconds, `tick * dt` |
| `gyro[3]` | `float` | body angular rate, rad/s (sim's noisy gyro model) |
| `mag_body[3]` | `float` | magnetic field direction in body frame (normalized dipole + noise) |
| `sun_body[3]` | `float` | fused coarse-sun-sensor unit vector, body frame |
| `flags` | `uint32` | bit 0 = `SITL_FLAG_SUN_VALID` |

**Actuator packet — 32 bytes, Python format `<Qd3fI`:**

| Field | Type | Meaning |
|---|---|---|
| `tick` | `uint64` | echoed sensor tick |
| `sim_time` | `double` | echoed seconds |
| `rw_torque[3]` | `float` | commanded body torque, N·m (allocated to wheels by the sim) |
| `reserved` | `uint32` | padding / future flags |

**MAS register map** (how the FSW application addresses the bridge — `memoryID` values,
also in `sitl_packets.h`):

| Register | ID | Access | Side effect |
|---|---|---|---|
| `SITL_REG_GYRO` | 0 | read | **blocking `recvfrom`** for a fresh sensor packet, then returns gyro |
| `SITL_REG_MAG_BODY` | 1 | read | returns mag from the cached packet (no I/O) |
| `SITL_REG_SUN_BODY` | 2 | read | returns sun vector from the cached packet (no I/O) |
| `SITL_REG_RW_TORQUE` | 16 | write | builds the actuator packet (echoing cached tick/time) and **`sendto`** |

This convention — *first gyro read starts the cycle, torque write ends it* — is what maps
Flightkit's request/response MAS model onto the lockstep exchange without any extra
synchronization primitives.

## 5. Simulation side (`sim/`)

### 5.1 Heritage and physical model

`sim/main.py` is a fork of the Elodin repository's `examples/cube-sat`. The physical
model is an OreSat-inspired 3U CubeSat:

| Parameter | Value |
|---|---|
| Orbit | circular, 400 km altitude (radius = 6378.1 km + 400 km) |
| Initial attitude rate | 80 deg/s about normalized `[1,1,1]` (the tumble) |
| Mass | 2.8252 kg |
| Principal inertia `j` | `[15204079.7, 14621352.6, 6237758.3] * 1e-9` kg·m² |
| Gravity | EGM08 spherical-harmonic field (degree 10 by default, configurable) |
| Integrator | semi-implicit Euler via `el.six_dof` |
| Sim rate | 120 Hz default (`CUBESAT_SIM_RATE`) |

Entity graph (entity IDs as they appear in elodin-db and the editor):

- `ore_sat` — the spacecraft body + sensors + MEKF state + command components
- `rw_1`, `rw_2`, `rw_3` — reaction wheels on body X/Y/Z axes, linked by `rw_edge`
- `css_0` … `css_5` — six coarse sun sensors on the ±X/±Y/±Z faces (90° FOV), linked by `css_edge`
- `earth` — visual reference body rotating at sidereal rate

### 5.2 Sensor models

All run inside the JAX pipeline each tick:

- **Gyro** (`ore_sat.gyro_omega`): true body rate (world angular velocity rotated into
  body frame) + Gaussian noise (σ ≈ 3.16e-7). The upstream example's artificial
  `+2.0 rad/s` bias has been **removed** so a rate-damping controller sees true rate.
- **Magnetometer** (`ore_sat.mag_value` / `ore_sat.mag_ref`): tilted-dipole field model
  evaluated at the orbital position, normalized; body measurement adds σ = 0.01 noise.
  Not IGRF/WMM.
- **Coarse sun sensors** (`css_N.css_value` → fused `ore_sat.css_reading`): per-sensor
  cosine response within FOV + noise, fused across the six faces into a body-frame unit
  vector via graph fold. The "sun" reference (`ore_sat.sun_pos`) is the **radial
  direction from Earth's center** — a stand-in, not an ephemeris (see §12).

### 5.3 The physics pipeline

```python
system = el.six_dof(
    sys=sensors            # gyro + mag + CSS models
    | kalman_filter        # MEKF — reference-only estimate (see below)
    | external_torque      # rw_torque_cmd (FSW) -> ControlForce
    | actuator_allocator   # body torque -> per-wheel axis projections
    | rw_effector          # wheel reaction torques -> body force
    | gravity_effector,    # EGM08 gravity
    integrator=el.Integrator.SemiImplicit,
)
```

Differences from the upstream `cube-sat` example, and why:

| Upstream system | Status here | Rationale |
|---|---|---|
| `kalman_filter` (MEKF) | **kept, reference-only** | publishes `att_est` / `ang_vel_est` / `bias_est` for comparison against the FSW; nothing consumes them for control |
| `control` (Yang-LQR) + `earth_point` (nadir goal) | **bypassed** | the Flightkit binary owns control; `external_torque` injects its command into the same `ControlForce` slot the LQR used to fill |
| `actuator_allocator`, `rw_effector` | kept | preserves the wheel-axis allocation and reaction-torque path |
| `rw_drag`, `saturate_force`, `calculate_speed` | **defined but excluded from the pipeline** | with wheel momentum saturation (0.04 N·m·s) active, the simple rate damper detumbled to ~33 deg/s and then wound back up past 300 deg/s as wheels saturated — momentum management (desaturation) is future work; see §12 |
| gyro `+2.0 rad/s` bias | removed | demo disturbance in the upstream example; would defeat naive rate damping |
| EGM08 degree 64 | degree 10 default | SITL iteration speed; configurable via `CUBESAT_EGM_DEGREE` |

The MEKF (multiplicative extended Kalman filter, two vector observations: magnetometer
and sun vector) and the LQR machinery remain in the file verbatim from upstream so they
can be re-enabled or ported to C later.

### 5.4 The command seam

```python
RwTorqueCmd = Annotated[
    jax.Array,
    el.Component(
        "rw_torque_cmd",
        el.ComponentType(el.PrimitiveType.F64, (3,)),
        metadata={"external_control": "true", "element_names": "tx,ty,tz"},
    ),
]

@el.map
def external_torque(cmd: RwTorqueCmd) -> ControlForce:
    return el.SpatialForce(torque=cmd)
```

The FSW commands a **body torque**; the sim's `actuator_allocator` projects it onto the
three wheel axes exactly as it did for the original LQR. (An alternative — commanding
per-wheel torques directly — would bypass the allocator; body torque was chosen as the
simpler, equally faithful first interface.)

### 5.5 `post_step` responsibilities

`sitl_post_step(tick, ctx)` in `sim/main.py` runs after each physics commit:

1. Batch-read `ore_sat.gyro_omega`, `mag_value`, `css_reading`, `world_vel`,
   `ang_vel_est`, `att_est` from elodin-db (single lock acquisition).
2. Pack and send the sensor packet; block for the actuator reply
   (`SITLBridge.step`, §3 timeout policy).
3. Write the returned torque to `ore_sat.rw_torque_cmd`.
4. Append a row to `detumble_run.csv`:
   `t, wx, wy, wz, rate_dps, est_wx, est_wy, est_wz, att_x, att_y, att_z, att_w, tx, ty, tz`
   (measured gyro, MEKF rate estimate, MEKF quaternion, FSW torque — the comparison data).
5. Once per simulated second: print a status line (`rate`, `torque`, sync count,
   realtime factor) and flush the CSV.
6. On the final tick: stop the bridge, flush, print completion.

Lazy initialization on the first tick: the bridge binds/drains its socket *before* the
FSW (started concurrently by s10) needs to reply.

**Plant-only mode** (`CUBESAT_NO_SITL=1` or `--no-sitl`): skips the s10 recipe and all
UDP I/O; the spacecraft simply tumbles under physics. Useful for isolating sim-side changes:
`CUBESAT_NO_SITL=1 uv run elodin editor sim/main.py`.

### 5.6 Editor schematic

`w.schematic(...)` defines a 2x2 layout (written to `cube-sat.kdl`):

| | |
|---|---|
| **3D viewport** (chase cam on `ore_sat`, `earth.glb` + `oresat-low.glb` from `assets/`) | **`ore_sat.rw_torque_cmd`** — FSW torque command (N·m) |
| **`ore_sat.gyro_omega` vs `ore_sat.ang_vel_est`** — measured rate vs MEKF estimate (rad/s) | **`ore_sat.att_est`** — MEKF attitude quaternion |

This is the live FSW-vs-estimator comparison: the torque panel shows what the Flightkit
controller commands, the rate panel shows the gyro it acted on overlaid with the sim's
independent MEKF estimate, and the attitude panel shows the MEKF quaternion evolving as
the spacecraft detumbles and (in sun-point mode) reorients.

### 5.7 elodin-db's role

elodin-db is the sim's internal state store, the editor's data source, and the
`post_step` read/write surface (in-process, via `ctx.component_batch_operation` /
`ctx.write_component`). It is **not** the transport to the FSW — that is plain UDP. Each
run writes an auto-numbered `cubesat_sitl_dbNNN/` directory; telemetry can be exported
offline:

```bash
elodin-db export cubesat_sitl_db000 --format csv --flatten --join -o dbs/run000-csv
```

## 6. Flight software side (`fsw/`)

### 6.1 Flightkit in one paragraph

Flightkit is Bright Ascension's model-driven C flight-software kit. Software is described
in XML — **component types** (reusable blocks declaring tasks, services, actions,
parameters), **services** (interface contracts between components), **deployment types**
(wired sets of component instances forming one binary), and **missions** (deployments
bound to a board/OSAL/build-config). The `hfk` CLI generates C scaffolding and meson
build trees from the XML; `meson`/`ninja` compile the binary. Application logic never
touches hardware directly: it calls services, and **driver components** provide those
services against real buses — or, here, against the simulator.

This workspace (`fsw/workspace.xml`, name `fsw`, tooling 4.1.1) depends on the
`FlightkitFoundation:7.1.0` bundle, which supplies the `io.MAS` service definition, the
`Linux` board, the `Pthreads` OSAL, and the `LinuxPthreads` build config.

### 6.2 `ElodinSimBridge` — the simulation driver

A component type that **provides** the `io.MAS` service (provision named `data`) and owns
the two UDP sockets. Implementation
([`ElodinSimBridge.c`](fsw/library/component_types/ElodinSimBridge/ElodinSimBridge.c)):

- `localInit`: create + bind the sensor socket (`:9101`, `SO_REUSEADDR`), create the
  actuator socket targeting `127.0.0.1:9102`, zero the packet cache.
- `MAS_readData`: on `SITL_REG_GYRO`, perform the **blocking `recvfrom`** and cache the
  whole 56-byte packet; on `SITL_REG_MAG_BODY` / `SITL_REG_SUN_BODY`, serve from the
  cache (failing if no packet has ever arrived). Vector copies go through
  `offsetof`-based access to satisfy the strict packed-member compiler checks.
- `MAS_writeData`: on `SITL_REG_RW_TORQUE`, build the 32-byte actuator packet — echoing
  the cached packet's tick and sim time — and `sendto`.
- `MAS_writeReadData`: composed from write-then-read. `readModifyWrite`/`erase`: not
  implemented (not needed by this register map).
- `taskExchange`: an intentionally **idle** periodic task. The lockstep exchange is
  driven entirely by the controller's MAS calls; the task exists so the deployment has a
  bridge task slot without a second thread competing for UDP packets.

State is held in file-scope statics — a deliberate single-instance simplification (§12).

### 6.3 `AdcsController` — the flight controller

A component type that **requires** `io.MAS` (requirement named `sensorBus`) and runs one
periodic task, `control` (default period 1/120 s). Implementation
([`AdcsController.c`](fsw/library/component_types/AdcsController/AdcsController.c)):

```
read gyro (blocks until the sim's packet arrives — this paces the loop)
if mode == DETUMBLE and |w_i| < 1 deg/s on all axes:  mode = SUN_POINT   (one-way latch)
if mode == DETUMBLE:
    tau = clamp(-0.01 * gyro, +/-0.002)                       per axis
else (SUN_POINT):
    read sun vector
    err = b_hat x sun_body  with b_hat = +Z  =>  (-sun_y, sun_x, 0)
    tau = clamp(0.004 * err - 0.02 * gyro, +/-0.002)          per axis
write tau (sends the actuator packet)
```

| Constant | Value | Meaning |
|---|---|---|
| `gf32_TorqueLimit` | 0.002 N·m | per-axis clamp; matches the sim's `rw_force_clamp` |
| `gf32_DetumbleGain` | 0.01 N·m/(rad/s) | rate-damping gain (saturated while tumbling) |
| `gf32_PointKp` / `gf32_PointKd` | 0.004 / 0.02 | sun-pointing PD gains |
| mode threshold | 1 deg/s per axis | DETUMBLE → SUN_POINT transition |

Convergence intuition: body angular momentum at the initial tumble is roughly
`I·ω ≈ 0.015 × 1.4 ≈ 0.02 N·m·s` per axis; at the 0.002 N·m clamp the wheels remove that
in tens of seconds of sim time. The measured demo run (30 s sim @ 20 Hz): 80 → 0.20
deg/s minimum, 0.34 deg/s final-5% mean.

Because the controller only speaks MAS, retargeting to real hardware means replacing the
`ElodinSimBridge` instance with real bus/driver components in the deployment XML — the
controller source is unchanged. That is the core Flightkit value this prototype set out
to preserve.

### 6.4 Deployment and mission

[`CubeSatSitl/deploymentType.xml`](fsw/library/deployment_types/CubeSatSitl/deploymentType.xml)
wires the two instances:

```xml
<Component name="bridge" type="ElodinSimBridge">
  <Tasks><PeriodicTask name="exchange" priority="1"/></Tasks>
</Component>
<Component name="adcs" type="AdcsController">
  <Connections><Services>
    <Service name="sensorBus" component="bridge" service="data"/>
  </Services></Connections>
  <Tasks><PeriodicTask name="control" priority="2"/></Tasks>
</Component>
```

[`missions/CubeSatSitl/mission.xml`](fsw/missions/CubeSatSitl/mission.xml) binds the
deployment to a `generic.BasicLinuxAsset` with **Board=Linux, OSAL=Pthreads,
BuildConfig=LinuxPthreads** — a native desktop build (Flightkit treats even native builds
as cross builds via a crossfile).

The deployment intentionally contains **no ground comms stack** yet (no
TCPServer/PacketStream/CCSDS/AAS/PAS chain) — the minimal two-component binary keeps the
control loop easy to reason about. Adding the standard comms stack for Helix Lab
commanding is future work (§13).

## 7. Coordinate frames and units

- **World frame**: the upstream example's Earth-centered, inertial-like Cartesian frame
  (Earth at origin). The `earth` entity spins at sidereal rate for visualization; the
  editor schematic declares `coordinate frame=ECEF` for display purposes only.
- **Body frame**: the spacecraft's principal axes. Everything crossing the UDP boundary
  is body frame. The reaction wheels are aligned with body X/Y/Z; CSS normals are the
  ±X/±Y/±Z face directions; the sun-point controller's reference axis is body **+Z**.
- **Quaternions**: Elodin scalar-last convention `[x, y, z, w]` everywhere (components,
  CSV columns `att_x..att_w`).
- **Units**: SI throughout — rad/s, N·m, seconds. The only degrees appear in logs/plots
  (`rate_dps`) and the controller's mode threshold (converted to rad/s in C).
- **Wire format**: little-endian, packed, sizes asserted at compile time (C) and import
  time (Python) at **56 / 32 bytes**.

## 8. Build system and toolchain

### 8.1 Pinned tool versions

| Tool | Version / pin | Installed by |
|---|---|---|
| `elodin` CLI (editor/run) | v0.17.3 release binary | `scripts/install_elodin.sh` (official installer, `ELODIN_VERSION` overridable) |
| `elodin-db` CLI | v0.17.3 release binary | same script |
| `elodin` Python SDK | `==0.17.3` (matches CLI) | `uv sync` from `pyproject.toml` |
| Python | `>=3.13,<3.14` (`.python-version` → 3.13) | uv-managed CPython |
| `uv` | latest standalone installer | Python environment and command execution |
| `hfk` (Flightkit CLI) | system install (Java/OpenJDK 17 based) | Flightkit `.deb` package |
| meson / ninja / gcc | system (Ubuntu 22.04: meson 0.61, gcc 11) | Flightkit dependency set |

**Why the Python `<3.14` pin**: under CPython 3.14, the Elodin 0.17.3 SDK's
`World.spawn` rejects all archetypes (`ValueError: Not spawnable` — the binding's
dataclass-annotation introspection fails). 3.13 works; pin both `requires-python` and
`.python-version` and keep them until a fixed SDK release is adopted.

**Why CLI and SDK versions must match**: the sim process is launched by the CLI but
executes against the pip-installed SDK; protocol/API skew between them breaks startup.
Bump both together.

### 8.2 Flightkit build flow

`scripts/build_fsw.sh`:

```bash
hfk workspace prepare --root "$FSW_ROOT"        # unpack FlightkitFoundation + gen-one-c into .hfk/
hfk mission build  --root "$FSW_ROOT" CubeSatSitl   # generate model code + meson/ninja build
# → fsw/output/missions/CubeSatSitl/CubeSatSitl/Default/Default
```

`hfk` specifics learned the hard way (preserved here so nobody relearns them):

- `--root` is a **subcommand** argument (`hfk mission build --root <path> <name>`), not a
  global flag, and relative roots resolve against the process cwd — pass absolute paths.
- The `<Workspace name>` in `workspace.xml` **must equal the workspace directory name**
  (`fsw`), or `prepare` fails with an `UnexpectedXMLNameException`.
- After editing a `componentType.xml`, run `hfk component-type generate <Name>` — it
  regenerates headers/containers and writes a fresh `<Name>.template.c`, but never
  overwrites your `<Name>.c`. Diff against the template when the model changes.
- The generated meson setup compiles with `-Werror -std=gnu99 -Wdeclaration-after-statement
  -Wcast-align ...`. Practical consequences for component C code: declare all locals at
  the top of the block (C90 style), and never take the address of a packed struct member
  (use `offsetof` + byte copies, as `ElodinSimBridge.c` does).

### 8.3 Shared header inclusion

Both FSW components include the wire schema directly via a relative path
(`#include "../../../../bridge/sitl_packets.h"`), keeping `bridge/` the single source of
truth without touching the generated meson include paths. The `_Static_assert`s in that
header run inside the Flightkit build; the Python equivalents run in `tests/test_packets.py`
— either side drifting fails fast.

## 9. Runbook

```bash
# One-time setup: Elodin release binaries + Python env
bash scripts/install_elodin.sh
uv sync

# Build the Flightkit flight software
bash scripts/build_fsw.sh

# Full SITL in the editor (watch the 2x2 panels)
uv run elodin editor sim/main.py

# Full SITL headless (batch; writes cubesat_sitl_dbNNN + detumble_run.csv)
uv run elodin run sim/main.py

# Plant-only (no FSW): the satellite just tumbles
CUBESAT_NO_SITL=1 uv run elodin editor sim/main.py

# Python tests / detumble verification
uv run pytest
uv run python scripts/verify_run.py   # reads detumble_run.csv -> PASS/FAIL + rate_vs_time.png

# Cleanup
rm -rf cubesat_sitl_db[0-9]* dbs/ detumble_run.csv rate_vs_time.png
```

A fast headless verification loop (used to produce the reference numbers):

```bash
CUBESAT_SIM_TIME=30 CUBESAT_SIM_RATE=20 CUBESAT_EGM_DEGREE=2 CUBESAT_REALTIME=0 \
  uv run elodin run sim/main.py
uv run python scripts/verify_run.py
```

Direct Elodin-native equivalents: `uv run elodin editor sim/main.py`,
`uv run elodin run sim/main.py` (the `uv run` wrapper matters — the CLI must execute the
sim inside the project venv where the matching SDK lives).

## 10. Configuration reference

All sim knobs are environment variables read by
[`sim/config.py`](sim/config.py) (`CubeSatConfig`):

| Variable | Default | Effect |
|---|---|---|
| `CUBESAT_SIM_RATE` | `120.0` | physics + lockstep rate, Hz (`dt = 1/rate`) |
| `CUBESAT_SIM_TIME` | `180.0` | run length, seconds (`max_ticks = time/dt`) |
| `CUBESAT_PLAYBACK_SPEED` | `60.0` | editor default playback speed |
| `CUBESAT_EGM_DEGREE` | `10` | EGM08 gravity harmonic degree (2 = fast smoke, 64 = high fidelity) |
| `CUBESAT_BRIDGE_TIMEOUT_MS` | `1000` | sim-side `recvfrom` timeout per tick |
| `CUBESAT_REALTIME` | `1` | `0` disables wall-clock pacing (run as fast as possible) |
| `CUBESAT_NO_SITL` | unset | `1` = plant-only mode (no FSW launch, no UDP) |

FSW-side constants (ports, register IDs, flags) live in `bridge/sitl_packets.h`; control
gains live at the top of `AdcsController.c`. Both are compile-time by design at this
stage — runtime-settable Parameters are future work (§13).

The FSW task periods in the component XML default to `0.008333…` s (120 Hz) to match the
default sim rate; because the loop is recv-paced (§3), they do not need retuning when
`CUBESAT_SIM_RATE` changes.

## 11. Testing and verification

### 11.1 Unit tests (`uv run pytest`, also CI)

| File | Coverage |
|---|---|
| `tests/test_packets.py` | packet sizes are exactly 56/32 bytes (mirror of the C `_Static_assert`s) + full pack/unpack roundtrips |
| `tests/test_frames.py` | body-frame vector values survive the wire format bit-exactly; sun vector stays unit-norm |
| `tests/test_controller.py` | Python mirror of the C control laws: detumble torque opposes rate, saturates correctly at ±0.002; sun-point cross-product error has the right sign/direction |

The controller tests intentionally duplicate the C constants (`0.002 / 0.01 / 0.004 /
0.02`) — if you tune the C, update the mirror, which is the point: it forces the change
to be deliberate.

### 11.2 End-to-end verification (`uv run python scripts/verify_run.py`)

`scripts/verify_run.py` reads `detumble_run.csv` from the latest run, plots
`rate_vs_time.png`, and applies the acceptance criterion:

> **PASS** iff the mean body-rate norm over the final 5% of samples is **< 1.0 deg/s**.

Reference result (30 s sim, 20 Hz, EGM degree 2): initial 80.000 → minimum 0.201 →
final-5% mean **0.341 deg/s**.

### 11.3 CI

`.github/workflows/ci.yml` runs `uv sync` + `pytest` on every push/PR. The Flightkit
build job is present but disabled (`if: false`): the Flightkit toolchain is proprietary
and must be installed on the runner, so `bash scripts/build_fsw.sh` and the headless
detumble regression remain local checks.

### 11.4 Manual checks worth knowing

- **Lockstep liveness**: the once-per-second status line prints `sync=N`; it should track
  sim seconds × sim rate exactly. Kill the FSW binary mid-run → timeout logs appear and
  the rate trace freezes on held torque; restart is not automatic (s10 owns the process).
- **Open-loop actuation sanity** (used during bring-up): hardcode a constant `+Z` torque
  in `AdcsController_taskControl` — the body must spin up about +Z in the viewport and
  flip with the sign.

## 12. Design decisions and known limitations

Honest list, in rough order of importance:

1. **Wheel saturation/friction excluded from the active pipeline.** The upstream
   `saturate_force` (momentum limit 0.04 N·m·s, torque clamp) and `rw_drag`
   (Stribeck/Coulomb friction) systems are still defined in `sim/main.py` but not piped.
   With them active, the pure rate damper detumbled to ~33 deg/s and then wound back up
   beyond 300 deg/s — wheels saturate, stored momentum has nowhere to go, and friction
   torques recirculate it. Proper handling needs momentum management (magnetorquer
   desaturation or wheel-speed-aware control). Decision: ship the clean detumble demo on
   ideal wheels, keep the high-fidelity systems one pipe-operator away.
2. **MEKF is reference-only.** The flight controller acts on raw gyro (detumble needs
   nothing more). The estimator runs in the sim purely as an independent comparison
   signal (editor panels, CSV). Porting MEKF + LQR into the C controller for full GNC
   parity is the natural next milestone.
3. **One-tick actuation latency** is inherent to the `external_control` pattern (torque
   from tick N applies during tick N+1). Negligible at 120 Hz relative to the spacecraft
   dynamics; worth remembering when comparing against an in-pipeline controller.
4. **Timeout = hold last torque, not safe-stop.** A real mission would zero torque or
   enter a safe mode on command loss; holding the last command keeps SITL runs smooth
   across transient stalls (e.g., FSW startup). Tick-echo desync detection makes the
   failure loud either way.
5. **Environment model simplifications inherited from the example**: the "sun" is the
   radial-from-Earth direction (not an ephemeris), the magnetic field is a tilted dipole
   (not IGRF/WMM), no drag/SRP/third-body. Fine for controls work; insufficient for
   mission-level pointing analysis.
6. **Sun-point mode is a one-way latch** (`DETUMBLE → SUN_POINT` at < 1 deg/s per axis,
   never back), and its PD law controls only two axes (error has no Z component — no
   rotation-about-sun-line control, which is correct but means the third axis is only
   rate-damped).
7. **`ElodinSimBridge` uses file-scope statics** for sockets and the packet cache —
   single-instance by construction. Multiple bridge instances would need the state moved
   into `ElodinSimBridge_t`.
8. **The FSW deployment has no ground comms stack** (no telemetry/telecommand path, no
   Helix Lab connectivity). The control loop is observable only through the sim side
   (elodin-db, CSV, editor).
9. **`Sensors` archetype field naming**: the fused CSS reading is stored in a field
   upstream named `star_reading_ref` — it is the coarse-sun reading, not a star tracker.
   Kept to minimize diff against the upstream example.
10. **Wire format favors simplicity over evolution**: fixed-size packed structs, a
    `flags` word and a reserved field are the only growth room. Versioning the schema is
    deliberate future work if/when the packet contents change.

## 13. Future work

- **Full GNC parity in C**: port the MEKF and Yang-LQR into `AdcsController` (the Python
  reference lives in `sim/main.py`; a Rust flight-oriented port exists in the Elodin
  repo under `fsw/roci/adcs/`). Extend the sensor packet (v2) with `mag_ref`, `sun_ref`,
  and position so the estimator has its reference vectors and guidance can do
  nadir-pointing.
- **Restore wheel saturation + add desaturation**: re-pipe `rw_drag | saturate_force |
  calculate_speed` and give the controller momentum management (magnetorquer model +
  B-dot desat, or wheel-speed feedback).
- **Ground segment**: add the standard Flightkit comms stack (TCPServer → PacketStream →
  CCSDS SpacePacket → AAS/PAS) to the deployment, expose ADCS mode/gains/telemetry as
  Actions/Parameters, and command the demo live from Helix Lab.
- **Higher-fidelity environment**: true sun ephemeris, IGRF/WMM magnetic field.
- **Alternative transport**: the FSW could speak Impeller2 directly to elodin-db
  (TCP `:2240`; C/C++ client examples exist in the Elodin repo) instead of UDP — more
  Elodin-native, at the cost of a heavier FSW-side dependency. UDP was chosen to match
  the established Elodin SITL pattern and keep the flight binary dependency-free.
- **Real hardware path**: rewire the deployment to real bus drivers (I2C/SPI/UART
  controllers from FlightkitFoundation) in place of `ElodinSimBridge`, cross-build for a
  real OBC target, and keep Elodin as the stimulus source for HITL.
- **Bounded headless detumble regression in CI**, once a Flightkit-capable runner exists.

## 14. Glossary

**Flightkit terms**

- **HELIX Flightkit / `hfk`** — Bright Ascension's model-driven C flight-software kit and
  its CLI (XML models → generated C + meson builds).
- **Workspace** — the root project (`workspace.xml` + `library/` + `missions/`); ours is
  `fsw/`. Depends on **bundles** — versioned artefact snapshots; we require
  `FlightkitFoundation:7.1.0`.
- **Component type** — reusable functional block (XML model + hand-written C) declaring
  Tasks, Services, Actions, Parameters. Instantiated as **components** in a
  **deployment type** (one binary's wiring), bound by a **mission** to a **board**
  (hardware abstraction), **OSAL** (OS abstraction), and **build config**.
- **Service** — an interface contract between components. **MAS** (Memory Access
  Service, `io.MAS`) is the register-style request/response service modeling I2C/SPI
  peripherals: `read`/`write`/`writeRead` operations addressed by `memoryID` +
  `memoryAddress`. Providers implement it; consumers call generated helpers
  (`<Name>_MAS_read<Service>` …).
- **Helix Lab** — Bright Ascension's ground software (not yet wired to this deployment).

**Elodin terms**

- **World / Component / System / Archetype** — Elodin's ECS: entities carry typed
  component state; `@el.map` / `@el.system` functions transform it each tick; archetypes
  bundle components for spawning.
- **`el.six_dof`** — built-in 6-DOF rigid-body dynamics wrapper; user systems pipe into
  it as effectors ahead of integration.
- **`external_control` metadata** — marks a component as externally written: the runtime
  pulls its latest DB value into the world each tick and never overwrites it from the
  pipeline. The actuator-injection mechanism (§5.4).
- **`post_step(tick, ctx)`** — per-tick callback after physics commit; `ctx`
  (`StepContext`) gives in-process DB reads/writes. Where the UDP exchange lives.
- **elodin-db / Impeller2** — time-series telemetry store + message bus (TCP `:2240`)
  behind the editor and the `post_step` API.
- **s10 / recipe** — Elodin's process supervisor; `el.s10.PyRecipe.process` declares the
  FSW binary so it is started/stopped with the sim.
- **Editor / schematic** — the 3D + plotting UI; layouts are declared in code (KDL) via
  `w.schematic(...)`.
