# Testing Report

## Build and Test Setup
- **Operating System:** Windows 11
- **IDE:** Visual Studio
- **Platform:** Win32 / x86
- **Libraries:** OpenGL, GLU and GLUT
- **Window Size:** 500x500 pixels
- **Grid:** 20x20 with 400 points

## Problem 1: Circle Rasterization Testing

| Test Case | What I Checked | Result |
| :--- | :--- | :--- |
| **Startup Grid** | Opened the program and checked the grid. | All 400 points were displayed properly. |
| **Drag Preview** | Clicked and dragged the mouse to draw a circle. | The circle followed the mouse correctly. |
| **Normal Circle** | Drew a medium-sized circle. | The nearest grid points were highlighted in blue. |
| **Small Circle** | Drew a small circle near the center. | The program selected the nearest grid points without crashing. |
| **Out-of-Bounds Drag** | Tested dragging the circle outside the grid. | Handled points outside the grid safely without errors. |

## Problem 2: Best-Fit Circle Testing

| Test Case | What I Checked | Result |
| :--- | :--- | :--- |
| **Point Selection** | Selected different grid points. | Selected points appeared in blue. |
| **Circle Fitting** | Selected multiple points and pressed `G`. | The best-fit circle was displayed. |
| **Clear Operation** | Pressed `C` after selecting points. | All selected points and the fitted circle were cleared. |
| **Minimum Points** | Tested with fewer than three points. | The program handled insufficient points. |
| **Straight-Line Points** | Selected points lying on a straight line. | The program detected an invalid or singular solution. |

## Extra Credit: Best-Fit Ellipse Testing
The ellipse fitting program was checked with different sets of selected points.

The main things checked were:
- Whether the program accepts enough input points.
- Whether it calculates the ellipse parameters.
- Whether the final ellipse matches the selected points.
- Whether it handles invalid input points properly.

## Conclusion
Both main programs were tested using different inputs and mouse operations.

The Circle Rasterization program displays the circle using nearby grid points. The Best-Fit Circle program calculates a circle based on the selected points. The extra-credit program also includes an ellipse-fitting implementation.

These programs helped me understand computer graphics, coordinate systems, circle drawing and least-squares fitting.
