#include "GridModel.h"
#include <algorithm>
#include <limits>

GridModel::GridModel()
    : _spacing(18.0)
{
    _points.reserve(ROWS * COLS);
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            _points.emplace_back(r, c, 0.0, 0.0, false);
        }
    }
    updateLayout(400, 400);
}

void GridModel::updateLayout(int canvasWidth, int canvasHeight) {
    if (canvasWidth <= 0 || canvasHeight <= 0) return;

    // Keep 10% margin on each side so edge points and outer circles have room
    double marginX = canvasWidth * 0.10;
    double marginY = canvasHeight * 0.10;

    double usableW = canvasWidth - 2.0 * marginX;
    double usableH = canvasHeight - 2.0 * marginY;

    double stepX = usableW / (COLS - 1);
    double stepY = usableH / (ROWS - 1);
    _spacing = std::min(stepX, stepY);

    double totalGridW = _spacing * (COLS - 1);
    double totalGridH = _spacing * (ROWS - 1);

    double startX = (canvasWidth - totalGridW) * 0.5;
    double startY = (canvasHeight - totalGridH) * 0.5;

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            int idx = r * COLS + c;
            _points[idx].x = startX + c * _spacing;
            _points[idx].y = startY + r * _spacing;
        }
    }
}

void GridModel::clearSelection() {
    for (auto& pt : _points) {
        pt.isSelected = false;
    }
}

int GridModel::findNearestPoint(double mouseX, double mouseY, double maxThreshold) const {
    int bestIndex = -1;
    double minDist = std::numeric_limits<double>::max();

    for (int i = 0; i < static_cast<int>(_points.size()); ++i) {
        double d = GeometryUtils::distance(mouseX, mouseY, _points[i].x, _points[i].y);
        if (d < minDist) {
            minDist = d;
            bestIndex = i;
        }
    }

    if (bestIndex != -1 && minDist <= maxThreshold) {
        return bestIndex;
    }
    return -1;
}

void GridModel::togglePoint(int index) {
    if (index >= 0 && index < static_cast<int>(_points.size())) {
        _points[index].isSelected = !_points[index].isSelected;
    }
}

void GridModel::setPointSelected(int index, bool selected) {
    if (index >= 0 && index < static_cast<int>(_points.size())) {
        _points[index].isSelected = selected;
    }
}

std::vector<GeometryUtils::Point2D> GridModel::getSelectedCoordinates() const {
    std::vector<GeometryUtils::Point2D> selected;
    for (const auto& pt : _points) {
        if (pt.isSelected) {
            selected.emplace_back(pt.x, pt.y);
        }
    }
    return selected;
}