import math

from go2_safe.safe_logic import device_sample_time


def test_republished_state_does_not_refresh_robot_sample():
    # A 1 Hz SDK sample may be republished at 20 Hz; its real age still grows.
    original = device_sample_time(10.0, 0.0)
    repeated = device_sample_time(12.6, 2.6)
    assert original == repeated
    assert 12.6 - repeated > 2.5


def test_unknown_or_invalid_device_age_never_becomes_fresh():
    for age in (math.nan, math.inf, -0.1):
        assert device_sample_time(10.0, age) == -math.inf
