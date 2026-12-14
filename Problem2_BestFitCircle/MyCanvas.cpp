#include "MyCanvas.h"
#include <iostream>
#include <cmath>

MyCanvas::MyCanvas()
{
    _grid.updateLayout(500, 500);
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);
    _grid.updateLayout(static_cast<int>(width), static_cast<int>(height));
}

void MyCanvas::display()
{
    clear();

    const auto& points = _grid.getPoints();
    for (const auto& pt : points) {
        if (pt.isSelected) {
            drawPoint(static_cast<GLint>(std::round(pt.x)),
                      static_cast<GLint>(std::round(pt.y)),
                      0, 90, 230);
        } else {
            drawPoint(static_cast<GLint>(std::round(pt.x)),
                      static_cast<GLint>(std::round(pt.y)),
                      160, 160, 160);
        }
    }

    if (_fitResult.success && _fitResult.radius > 0.5) {
        glLineWidth(2.2f);
        drawCircle(static_cast<GLint>(std::round(_fitResult.centerX)),
                   static_cast<GLint>(std::round(_fitResult.centerY)),
                   static_cast<GLuint>(std::round(_fitResult.radius)),
                   220, 30, 30);
        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        double threshold = _grid.getSpacing() * 0.45;
        int nearestIdx = _grid.findNearestPoint(static_cast<double>(x), static_cast<double>(y), threshold);

        if (nearestIdx != -1) {
            _grid.togglePoint(nearestIdx);
            refresh();
        }
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 'g':
    case 'G': {
        auto selectedPts = _grid.getSelectedCoordinates();
        _fitResult = CircleFitter::fitCircle(selectedPts);
        if (_fitResult.success) {
            std::cout << "[Problem 2] " << _fitResult.message
                      << " Center: (" << _fitResult.centerX << ", " << _fitResult.centerY
                      << "), Radius: " << _fitResult.radius << std::endl;
        } else {
            std::cout << "[Problem 2] Warning: " << _fitResult.message << std::endl;
        }
        refresh();
        break;
    }
    case 'c':
    case 'C':
        _grid.clearSelection();
        _fitResult = CircleFitResult();
        std::cout << "[Problem 2] Grid cleared." << std::endl;
        refresh();
        break;
    case 27:
        exit(0);
        break;
    default:
        break;
    }
}