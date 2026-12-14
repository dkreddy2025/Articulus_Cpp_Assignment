# C++ OpenGL/GLUT Grid Geometry Assignment

This project contains solutions for Circle Rasterization and Best-Fit Circle problems. It also includes an extra-credit Best-Fit Ellipse program.

The programs are developed using C++ and OpenGL/GLUT. Both main problems use an interactive 20x20 grid where users can select points and see the results.

## Folder Structure
- `Common/` – Contains the common grid layout and geometry helper functions.
- `Problem1_CircleRasterization/` – Contains the circle drawing and grid point selection program.
- `Problem2_BestFitCircle/` – Contains the program for selecting points and finding the best-fit circle.
- `Extra_Credit/` – Contains the best-fit ellipse implementation.
- `Documentation/` – Contains algorithm explanations, test cases, and screenshots.

## How to Build and Run
1. Open `Project.sln` from either Problem 1 or Problem 2 in Visual Studio.
2. Select **Win32** as the target platform.
3. Check that all required `.cpp`, `.h`, and `Common` folder files are included.
4. Press `Ctrl + Shift + B` to build the project.
5. Press `F5` to run the program.

## Controls

### Problem 1: Circle Rasterization
- **Left Click and Drag:** Select the circle center and adjust its radius.
- **Release Mouse Button:** Displays the circle and highlights the nearest grid points in blue.
- **Red Circles:** Show the inner and outer boundaries.
- **C:** Clear the grid.
- **Esc:** Close the program.

### Problem 2: Best-Fit Circle
- **Left Click:** Select or deselect grid points.
- **G:** Calculate and display the best-fit circle in red.
- **C:** Clear all selected points.
- **Esc:** Close the program.
