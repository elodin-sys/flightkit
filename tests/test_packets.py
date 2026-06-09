import numpy as np
import pytest

from bridge.packets import (
    ACTUATOR_SIZE,
    SENSOR_SIZE,
    ActuatorPacket,
    SensorPacket,
)


def test_sensor_packet_size_is_56_bytes():
    assert SENSOR_SIZE == 56


def test_sensor_packet_roundtrip():
    packet = SensorPacket(
        tick=42,
        sim_time=0.35,
        gyro=np.array([0.1, -0.2, 0.3], dtype=np.float32),
        mag_body=np.array([0.4, 0.5, -0.6], dtype=np.float32),
        sun_body=np.array([0.0, 0.0, 1.0], dtype=np.float32),
        flags=1,
    )
    out = SensorPacket.from_bytes(packet.pack())
    assert out.tick == packet.tick
    assert out.sim_time == pytest.approx(packet.sim_time)
    assert np.allclose(out.gyro, packet.gyro)
    assert np.allclose(out.mag_body, packet.mag_body)
    assert np.allclose(out.sun_body, packet.sun_body)
    assert out.flags == packet.flags


def test_actuator_packet_size_is_32_bytes():
    assert ACTUATOR_SIZE == 32


def test_actuator_packet_roundtrip():
    packet = ActuatorPacket(
        tick=84,
        sim_time=0.7,
        rw_torque=np.array([0.001, -0.002, 0.0005], dtype=np.float32),
    )
    out = ActuatorPacket.from_bytes(packet.pack())
    assert out.tick == packet.tick
    assert out.sim_time == pytest.approx(packet.sim_time)
    assert np.allclose(out.rw_torque, packet.rw_torque)
