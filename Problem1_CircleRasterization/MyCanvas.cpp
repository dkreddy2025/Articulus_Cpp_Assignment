#include "MyCanvas.h"
#include "../Common/GeometryUtils.h"
#include <iostream>
#include <cmath>

MyCanvas::MyCanvas()
    : _isDragging(false)
    , _hasCircle(false)
    , _centerX(0.0)
    , _centerY(0.0)
    , _radius(0.0)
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

    if (_isDragging && _radius > 0.5) {
        glLineWidth(2.0f);
        drawCircle(static_cast<GLint>(std::round(_centerX)),
                   static_cast<GLint>(std::round(_centerY)),
                   static_cast<GLuint>(std::round(_radius)),
                   0, 110, 240);
        glLineWidth(1.3f);
    } else if (_hasCircle && _radius > 0.5) {
        glLineWidth(2.8f);
        drawCircle(static_cast<GLint>(std::round(_centerX)),
                   static_cast<GLint>(std::round(_centerY)),
                   static_cast<GLuint>(std::round(_radius)),
                   0, 80, 220);

        if (_rasterResult.hasValidSelection) {
            glLineWidth(1.1f);
            drawCircle(static_cast<GLint>(std::round(_centerX)),
                       static_cast<GLint>(std::round(_centerY)),
                       static_cast<GLuint>(std::round(_rasterResult.innerRadius)),
                       220, 30, 30);

            drawCircle(static_cast<GLint>(std::round(_centerX)),
                       static_cast<GLint>(std::round(_centerY)),
                       static_cast<GLuint>(std::round(_rasterResult.outerRadius)),
                       220, 30, 30);
        }
        glLineWidth(1.3f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            _grid.clearSelection();
            _rasterResult = RasterizationResult();
            _centerX = static_cast<double>(x);
            _centerY = static_cast<double>(y);
            _radius = 0.0;
            _isDragging = true;
            _hasCircle = false;
        } else if (state == GLUT_UP && _isDragging) {
            _radius = GeometryUtils::distance(_centerX, _centerY, static_cast<double>(x), static_cast<double>(y));
            _isDragging = false;

            if (_radius > 1.0) {
                _hasCircle = true;
                _rasterResult = CircleRasterizer::rasterize(_grid, _centerX, _centerY, _radius);
                std::cout << "[Problem 1] Center: (" << _centerX << ", " << _centerY
                          << "), R: " << _radius
                          << ", Selected Points: " << _rasterResult.selectedIndices.size()
                          << ", R_inner: " << _rasterResult.innerRadius
                          << ", R_outer: " << _rasterResult.outerRadius << std::endl;
            } else {
                _hasCircle = false;
            }
        }
        refresh();
    }
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_isDragging) {
        _radius = GeometryUtils::distance(_centerX, _centerY, static_cast<double>(x), static_cast<double>(y));
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == 27) {
        exit(0);
    } else if (key == 'c' || key == 'C') {
        _grid.clearSelection();
        _rasterResult = RasterizationResult();
        _isDragging = false;
        _hasCircle = false;
        refresh();
    }
}