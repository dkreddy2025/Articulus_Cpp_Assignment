#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include <vector>
#include <string>
#include "../Common/GeometryUtils.h"

struct CircleFitResult {
    bool success;
    double centerX;
    double centerY;
    double radius;
    std::string message;

    CircleFitResult()
        : success(false), centerX(0.0), centerY(0.0), radius(0.0) {}
};

class CircleFitter {
public:
    static CircleFitResult fitCircle(const std::vector<GeometryUtils::Point2D>& points);

private:
    static bool solveLinearSystem3x3(double A[3][4], double x[3]);
};

#endif // CIRCLE_FITTER_H
