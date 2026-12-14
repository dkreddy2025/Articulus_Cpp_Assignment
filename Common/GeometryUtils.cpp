#include "GeometryUtils.h"

namespace GeometryUtils {

    double normalizeAngle(double angleRad) {
        const double TWO_PI = 2.0 * std::acos(-1.0);
        double res = std::fmod(angleRad, TWO_PI);
        if (res < 0.0) {
            res += TWO_PI;
        }
        return res;
    }

} // namespace GeometryUtils