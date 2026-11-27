"""Recovery movement floor is robot-specific, independently configured from limits."""
import math


def validate_backup(speed, minimum):
    if not math.isfinite(minimum) or minimum <= 0:
        raise ValueError('min_backup_mps must be finite and positive')
    if not math.isfinite(speed) or speed < minimum:
        raise ValueError(f'backup_speed_mps {speed} < {minimum} m/s configured robot movement floor')
    return speed
