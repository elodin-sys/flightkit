import numpy as np

from bridge.packets import SensorPacket


def test_sensor_packet_vectors_are_body_frame_si_values():
    packet = SensorPacket(
        tick=1,
        sim_time=0.1,
        gyro=np.array([1.0, 2.0, 3.0], dtype=np.float32),
        mag_body=np.array([0.0, 1.0, 0.0], dtype=np.float32),
        sun_body=np.array([0.0, 0.0, 1.0], dtype=np.float32),
        flags=1,
    )
    out = SensorPacket.from_bytes(packet.pack())
    assert np.allclose(out.gyro, [1.0, 2.0, 3.0])
    assert np.allclose(out.mag_body, [0.0, 1.0, 0.0])
    assert np.allclose(out.sun_body, [0.0, 0.0, 1.0])
    assert np.linalg.norm(out.sun_body) == 1.0
