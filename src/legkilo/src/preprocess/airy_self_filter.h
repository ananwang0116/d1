#pragma once

#include <cmath>

namespace legkilo {
// Airy raw axes: front=raw z, left=raw y, up=-raw x. Mount values are
// provisional and describe the robot's IMU-projected ground frame.
struct AirySelfFilter {
    bool enabled = false;
    double front_x = 0.0, front_y = 0.0, lidar_height = 0.0;
    double half_length = 0.0, half_width = 0.0;
    double min_z = 0.0, max_z = 0.0;
    double sparse_extra_width = 0.0;

    bool in_sparse_band(double raw_x, double raw_y, double raw_z) const {
        const double x = raw_z + front_x, y = raw_y + front_y, z = -raw_x + lidar_height;
        return enabled && sparse_extra_width > 0 && std::abs(x) <= half_length &&
               std::abs(y) > half_width && std::abs(y) <= half_width + sparse_extra_width &&
               z >= min_z && z <= max_z;
    }

    bool contains(double raw_x, double raw_y, double raw_z) const {
        if (!enabled) return false;
        const double x = raw_z + front_x;
        const double y = raw_y + front_y;
        const double z = -raw_x + lidar_height;
        return std::abs(x) <= half_length && std::abs(y) <= half_width &&
               z >= min_z && z <= max_z;
    }
};
}  // namespace legkilo
