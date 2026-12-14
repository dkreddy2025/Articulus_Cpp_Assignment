#include "CircleFitter.h"
#include <cmath>
#include <algorithm>

bool CircleFitter::solveLinearSystem3x3(double M[3][4], double sol[3]) {
    const double EPS = 1e-9;

    for (int col = 0; col < 3; ++col) {
        int pivotRow = col;
        double maxVal = std::abs(M[col][col]);
        for (int row = col + 1; row < 3; ++row) {
            if (std::abs(M[row][col]) > maxVal) {
                maxVal = std::abs(M[row][col]);
                pivotRow = row;
            }
        }

        if (maxVal < EPS) {
            return false;
        }

        if (pivotRow != col) {
            for (int k = col; k < 4; ++k) {
                std::swap(M[col][k], M[pivotRow][k]);
            }
        }

        for (int row = col + 1; row < 3; ++row) {
            double factor = M[row][col] / M[col][col];
            for (int k = col; k < 4; ++k) {
                M[row][k] -= factor * M[col][k];
            }
        }
    }

    for (int i = 2; i >= 0; --i) {
        double sum = M[i][3];
        for (int j = i + 1; j < 3; ++j) {
            sum -= M[i][j] * sol[j];
        }
        if (std::abs(M[i][i]) < EPS) {
            return false;
        }
        sol[i] = sum / M[i][i];
    }

    return true;
}

CircleFitResult CircleFitter::fitCircle(const std::vector<GeometryUtils::Point2D>& points) {
    CircleFitResult result;

    if (points.size() < 3) {
        result.message = "Insufficient points: select at least 3 non-collinear points.";
        return result;
    }

    double meanX = 0.0, meanY = 0.0;
    for (const auto& p : points) {
        meanX += p.x;
        meanY += p.y;
    }
    meanX /= points.size();
    meanY /= points.size();

    double S_uu = 0.0, S_uv = 0.0, S_vv = 0.0;
    double S_u = 0.0, S_v = 0.0;
    double S_uz = 0.0, S_vz = 0.0, S_z = 0.0;

    for (const auto& p : points) {
        double u = p.x - meanX;
        double v = p.y - meanY;
        double z = u * u + v * v;

        S_uu += u * u;
        S_uv += u * v;
        S_vv += v * v;
        S_u  += u;
        S_v  += v;
        S_uz += u * z;
        S_vz += v * z;
        S_z  += z;
    }

    double aug[3][4] = {
        { S_uu, S_uv, S_u, -S_uz },
        { S_uv, S_vv, S_v, -S_vz },
        { S_u,  S_v,  static_cast<double>(points.size()), -S_z }
    };

    double coeffs[3] = { 0.0, 0.0, 0.0 };
    if (!solveLinearSystem3x3(aug, coeffs)) {
        result.message = "Invalid/degenerate fit: selected points are collinear or identical.";
        return result;
    }

    double A = coeffs[0];
    double B = coeffs[1];
    double C = coeffs[2];

    double localCenterX = -A / 2.0;
    double localCenterY = -B / 2.0;
    double radiusSq = (A * A + B * B) / 4.0 - C;

    if (radiusSq <= 1e-6 || !std::isfinite(radiusSq)) {
        result.message = "Numerical error: computed radius is invalid.";
        return result;
    }

    result.centerX = localCenterX + meanX;
    result.centerY = localCenterY + meanY;
    result.radius = std::sqrt(radiusSq);

    if (!std::isfinite(result.centerX) || !std::isfinite(result.centerY) || !std::isfinite(result.radius)) {
        result.message = "Numerical instability detected in fitted circle parameters.";
        return result;
    }

    result.success = true;
    result.message = "Best-fit circle computed successfully.";
    return result;
}