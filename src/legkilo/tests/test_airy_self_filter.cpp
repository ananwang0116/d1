#include "preprocess/airy_self_filter.h"
#include <cassert>
#include <limits>
int main() {
    legkilo::AirySelfFilter f;
    assert(!f.contains(0.45, 0.26, 0.072));
    f.enabled = true;
    f.front_x = 0.348; f.front_y = 0.003; f.lidar_height = 0.5;
    f.half_length = 0.57; f.half_width = 0.30; f.min_z = -0.2; f.max_z = 0.8;
    // Raw (x,y,z) -> body point (0.420,0.263,0.050), an observed near return.
    assert(f.contains(0.45, 0.26, 0.072));
    assert(f.contains(0.45, -0.263, 0.072));
    assert(!f.contains(0.45, 0.32, 0.072));  // side obstacle remains
    assert(!f.contains(0.45, 0.00, 0.40));   // obstacle ahead remains
    assert(!f.contains(-0.4, 0.00, 0.0));    // overhead point remains
    assert(!f.contains(std::numeric_limits<double>::quiet_NaN(), 0.0, 0.0));
}
