#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "../Common/GridModel.h"
#include "CircleRasterizer.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void reshape(GLuint width, GLuint height) override;
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    GridModel _grid;
    bool _isDragging;
    bool _hasCircle;
    double _centerX;
    double _centerY;
    double _radius;
    RasterizationResult _rasterResult;
};

#endif // MyCanvas_h