import pytest
from go2_mot.recover_config import validate_backup


def test_wheel_test_floor_allows_low_speed_but_legacy_default_still_rejects():
    assert validate_backup(0.08, 0.02) == 0.08
    with pytest.raises(ValueError):
        validate_backup(0.08, 0.13)


@pytest.mark.parametrize('speed,floor', [(float('nan'), .02), (.08, 0), (.08, float('nan')), (.01, .02)])
def test_invalid_floor_or_motion_is_rejected(speed, floor):
    with pytest.raises(ValueError):
        validate_backup(speed, floor)
