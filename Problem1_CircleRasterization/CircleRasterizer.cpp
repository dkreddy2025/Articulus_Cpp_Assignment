#include "CircleRasterizer.h"
#include "../Common/GeometryUtils.h"
#include <cmath>
#include <algorithm>
#include <limits>

RasterizationResult CircleRasterizer::rasterize(
    GridModel& grid,
    double centerX,
    double centerY,
    double radius)
{
    RasterizationResult result;
    grid.clearSelection();

    if (radius <= 1e-3) {
        return result;
    }

    const auto& points = grid.getPoints();
    double spacing = grid.getSpacing();
    double radialTolerance = spacing * 0.60;

    const double TWO_PI = 2.0 * std::acos(-1.0);
    int numSectors = static_cast<int>(std::round((TWO_PI * radius) / spacing));
    numSectors = std::max(8, std::min(72, numSectors));

    std::vector<int> bestSectorIdx(numSectors, -1);
    std::vector<double> bestSectorErr(numSectors, std::numeric_limits<double>::max());

    for (int i = 0; i < static_cast<int>(points.size()); ++i) {
        double dx = points[i].x - centerX;
        double dy = points[i].y - centerY;
        double dist = std::sqrt(dx * dx + dy * dy);
        double radialError = std::abs(dist - radius);

        if (radialError <= radialTolerance) {
            double angle = GeometryUtils::normalizeAngle(std::atan2(dy, dx));
            int sector = static_cast<int>((angle / TWO_PI) * numSectors) % numSectors;

            if (radialError < bestSectorErr[sector]) {
                bestSectorErr[sector] = radialError;
                bestSectorIdx[sector] = i;
            }
        }
    }

    double minR = std::numeric_limits<double>::max();
    double maxR = 0.0;

    for (int idx : bestSectorIdx) {
        if (idx != -1 && !points[idx].isSelected) {
            grid.setPointSelected(idx, true);
            result.selectedIndices.push_back(idx);

            double d = GeometryUtils::distance(centerX, centerY, points[idx].x, points[idx].y);
            minR = std::min(minR, d);
            maxR = std::max(maxR, d);
        }
    }

    if (!result.selectedIndices.empty()) {
        result.hasValidSelection = true;
        result.innerRadius = minR;
        result.outerRadius = maxR;
    }

    return result;
}