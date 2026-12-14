#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include <vector>
#include "GeometryUtils.h"

struct GridPoint {
    int row;
    int col;
    double x;
    double y;
    bool isSelected;

    GridPoint(int r = 0, int c = 0, double px = 0.0, double py = 0.0, bool sel = false)
        : row(r), col(c), x(px), y(py), isSelected(sel) {}
};

class GridModel {
public:
    static const int ROWS = 20;
    static const int COLS = 20;

    GridModel();

    // Recomputes 20x20 grid positions centered in canvas with margins, preserving selection state
    void updateLayout(int canvasWidth, int canvasHeight);

    // Resets all points to unselected (gray)
    void clearSelection();

    // Finds the nearest point index within maxThreshold pixels; returns -1 if none is close enough
    int findNearestPoint(double mouseX, double mouseY, double maxThreshold) const;

    // Toggles selection state of a valid point index
    void togglePoint(int index);

    // Sets selection state explicitly
    void setPointSelected(int index, bool selected);

    // Accessors
    const std::vector<GridPoint>& getPoints() const { return _points; }
    std::vector<GeometryUtils::Point2D> getSelectedCoordinates() const;
    double getSpacing() const { return _spacing; }

private:
    std::vector<GridPoint> _points;
    double _spacing;
};

#endif // GRID_MODEL_H