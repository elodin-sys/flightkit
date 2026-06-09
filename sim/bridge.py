"""Lockstep UDP bridge between Elodin and the Flightkit FSW binary."""

from __future__ import annotations

import socket
from typing import Optional

import numpy as np

from bridge.packets import (
    ACTUATOR_SIZE,
    DEFAULT_HOST,
    PORT_ACTUATORS,
    PORT_SENSORS,
    ActuatorPacket,
    SensorPacket,
)


class SITLBridge:
    """Blocking sensor->actuator bridge used from Elodin's post_step callback."""

    def __init__(
        self,
        host: str = DEFAULT_HOST,
        sensor_port: int = PORT_SENSORS,
        actuator_port: int = PORT_ACTUATORS,
        timeout_ms: int = 1000,
    ):
        self.host = host
        self.sensor_port = sensor_port
        self.actuator_port = actuator_port
        self.timeout_ms = timeout_ms
        self._sensor_socket: Optional[socket.socket] = None
        self._actuator_socket: Optional[socket.socket] = None
        self._started = False
        self._step_count = 0
        self._last_torque = np.zeros(3, dtype=np.float32)

    def start(self) -> None:
        if self._started:
            return

        self._sensor_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._actuator_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._actuator_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self._actuator_socket.bind(("0.0.0.0", self.actuator_port))
        self._actuator_socket.settimeout(self.timeout_ms / 1000.0)

        self._actuator_socket.setblocking(False)
        drained = 0
        try:
            while True:
                self._actuator_socket.recv(1024)
                drained += 1
        except BlockingIOError:
            pass
        self._actuator_socket.setblocking(True)
        self._actuator_socket.settimeout(self.timeout_ms / 1000.0)

        self._started = True
        self._step_count = 0
        print(
            f"[SITLBridge] Started: sensors->{self.host}:{self.sensor_port}, "
            f"actuators<-0.0.0.0:{self.actuator_port}, drained={drained}"
        )

    def stop(self) -> None:
        for sock in (self._sensor_socket, self._actuator_socket):
            if sock is not None:
                sock.close()
        self._sensor_socket = None
        self._actuator_socket = None
        self._started = False
        print(f"[SITLBridge] Stopped after {self._step_count} synchronized steps")

    def step(self, packet: SensorPacket) -> np.ndarray:
        if not self._started or self._sensor_socket is None or self._actuator_socket is None:
            raise RuntimeError("SITLBridge.start() must be called before step()")

        self._sensor_socket.sendto(packet.pack(), (self.host, self.sensor_port))

        try:
            data, _ = self._actuator_socket.recvfrom(ACTUATOR_SIZE)
            actuator = ActuatorPacket.from_bytes(data)
            if actuator.tick != packet.tick:
                raise TimeoutError(
                    f"desynchronized actuator tick {actuator.tick}, expected {packet.tick}"
                )
            self._last_torque = actuator.rw_torque.copy()
            self._step_count += 1
            return self._last_torque
        except socket.timeout as exc:
            raise TimeoutError(
                f"no actuator packet within {self.timeout_ms} ms at tick {packet.tick}"
            ) from exc

    @property
    def step_count(self) -> int:
        return self._step_count

    @property
    def last_torque(self) -> np.ndarray:
        return self._last_torque.copy()
