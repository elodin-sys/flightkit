import numpy as np


TORQUE_LIMIT = 0.002
DETUMBLE_GAIN = 0.01
POINT_KP = 0.004
POINT_KD = 0.02


def clamp(values):
    return np.clip(values, -TORQUE_LIMIT, TORQUE_LIMIT)


def detumble_torque(gyro):
    return clamp(-DETUMBLE_GAIN * np.asarray(gyro))


def sun_point_torque(gyro, sun_body):
    gyro = np.asarray(gyro)
    sun_body = np.asarray(sun_body)
    error = np.array([-sun_body[1], sun_body[0], 0.0])
    return clamp(POINT_KP * error - POINT_KD * gyro)


def test_detumble_torque_opposes_body_rate():
    gyro = np.array([0.8, -0.4, 0.1])
    torque = detumble_torque(gyro)
    assert np.all(np.sign(torque) == -np.sign(gyro))
    assert np.all(np.abs(torque) <= TORQUE_LIMIT)


def test_detumble_saturates_large_rates():
    torque = detumble_torque(np.array([10.0, -10.0, 1.0]))
    assert np.allclose(torque, np.array([-TORQUE_LIMIT, TORQUE_LIMIT, -TORQUE_LIMIT]))


def test_sun_pointing_cross_product_direction():
    # Body +Z should rotate toward a +X body-frame sun vector via +Y torque.
    torque = sun_point_torque(np.zeros(3), np.array([1.0, 0.0, 0.0]))
    assert torque[1] > 0.0
    assert torque[0] == 0.0
    assert torque[2] == 0.0
