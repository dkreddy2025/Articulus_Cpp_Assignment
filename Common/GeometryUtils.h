#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include <cmath>

namespace GeometryUtils {

    struct Point2D {
        double x;
        double y;

        Point2D(double px = 0.0, double py = 0.0) : x(px), y(py) {}
    };

    // Euclidean distance between two 2D points
    inline double distance(double x1, double y1, double x2, double y2) {
        double dx = x2 - x1;
        double dy = y2 - y1;
        return std::sqrt(dx * dx + dy * dy);
    }

    inline double distance(const Point2D& p1, const Point2D& p2) {
        return distance(p1.x, p1.y, p2.x, p2.y);
    }

    // Normalize an angle in radians to [0, 2*PI)
    double normalizeAngle(double angleRad);

} // namespace GeometryUtils

#endif // GEOMETRY_UTILS_H