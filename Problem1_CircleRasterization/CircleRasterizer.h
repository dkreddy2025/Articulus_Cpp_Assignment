#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H

#include <vector>
#include "../Common/GridModel.h"

struct RasterizationResult {
    bool hasValidSelection;
    std::vector<int> selectedIndices;
    double innerRadius;
    double outerRadius;

    RasterizationResult()
        : hasValidSelection(false), innerRadius(0.0), outerRadius(0.0) {}
};

class CircleRasterizer {
public:
    static RasterizationResult rasterize(
        GridModel& grid,
        double centerX,
        double centerY,
        double radius
    );
};

#endif // CIRCLE_RASTERIZER_H
