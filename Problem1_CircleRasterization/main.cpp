#include "MyCanvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();
    canvas->create(500, 500, "Problem 1 - Circle Rasterization");
    glutMainLoop();
    return 0;
}