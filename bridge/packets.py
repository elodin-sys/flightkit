"""UDP packet schema shared by the Elodin sim and Flightkit FSW."""

from __future__ import annotations

import struct
from dataclasses import dataclass, field

import numpy as np

DEFAULT_HOST = "127.0.0.1"
PORT_SENSORS = 9101
PORT_ACTUATORS = 9102

FLAG_SUN_VALID = 1 << 0

REG_GYRO = 0
REG_MAG_BODY = 1
REG_SUN_BODY = 2
REG_RW_TORQUE = 16

SENSOR_FORMAT = "<Qd3f3f3fI"
ACTUATOR_FORMAT = "<Qd3fI"

SENSOR_SIZE = struct.calcsize(SENSOR_FORMAT)
ACTUATOR_SIZE = struct.calcsize(ACTUATOR_FORMAT)


@dataclass
class SensorPacket:
    tick: int = 0
    sim_time: float = 0.0
    gyro: np.ndarray = field(default_factory=lambda: np.zeros(3, dtype=np.float32))
    mag_body: np.ndarray = field(default_factory=lambda: np.zeros(3, dtype=np.float32))
    sun_body: np.ndarray = field(default_factory=lambda: np.zeros(3, dtype=np.float32))
    flags: int = 0

    def pack(self) -> bytes:
        return struct.pack(
            SENSOR_FORMAT,
            self.tick,
            self.sim_time,
            *np.asarray(self.gyro, dtype=np.float32)[:3],
            *np.asarray(self.mag_body, dtype=np.float32)[:3],
            *np.asarray(self.sun_body, dtype=np.float32)[:3],
            self.flags,
        )

    @classmethod
    def from_bytes(cls, data: bytes) -> "SensorPacket":
        if len(data) < SENSOR_SIZE:
            raise ValueError(f"sensor packet too short: {len(data)} < {SENSOR_SIZE}")
        values = struct.unpack(SENSOR_FORMAT, data[:SENSOR_SIZE])
        return cls(
            tick=int(values[0]),
            sim_time=float(values[1]),
            gyro=np.asarray(values[2:5], dtype=np.float32),
            mag_body=np.asarray(values[5:8], dtype=np.float32),
            sun_body=np.asarray(values[8:11], dtype=np.float32),
            flags=int(values[11]),
        )


@dataclass
class ActuatorPacket:
    tick: int = 0
    sim_time: float = 0.0
    rw_torque: np.ndarray = field(default_factory=lambda: np.zeros(3, dtype=np.float32))

    def pack(self) -> bytes:
        return struct.pack(
            ACTUATOR_FORMAT,
            self.tick,
            self.sim_time,
            *np.asarray(self.rw_torque, dtype=np.float32)[:3],
            0,
        )

    @classmethod
    def from_bytes(cls, data: bytes) -> "ActuatorPacket":
        if len(data) < ACTUATOR_SIZE:
            raise ValueError(f"actuator packet too short: {len(data)} < {ACTUATOR_SIZE}")
        values = struct.unpack(ACTUATOR_FORMAT, data[:ACTUATOR_SIZE])
        return cls(
            tick=int(values[0]),
            sim_time=float(values[1]),
            rw_torque=np.asarray(values[2:5], dtype=np.float32),
        )
