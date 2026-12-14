# Algorithm Explanation

## 1. Common 20x20 Grid
Both programs use a 20x20 grid with 400 points. The grid is displayed using OpenGL in a 2D window.

When the user clicks the mouse, the coordinates are converted because mouse coordinates and OpenGL coordinates use different starting positions.

The grid also remains proportional when the window is resized, and a small margin is maintained so that the grid stays in the center.

## 2. Problem 1: Circle Rasterization

### How Grid Points Are Selected
When the user draws a circle by dragging the mouse, the program finds the distance between every grid point and the circle boundary. It checks which points are closest to the circle.

1. The program calculates the distance of each grid point from the circle center.
2. It compares this distance with the radius of the circle.
3. Points that are too far from the circle are ignored.
4. The circle is divided into small sections.
5. From each section, the program selects the closest grid point.

This helps to display the circle boundary using the available grid points.

### Inner and Outer Circles
After selecting the boundary points, the program calculates their distances from the center.
- **Inner Radius:** The smallest distance among the selected points.
- **Outer Radius:** The largest distance among the selected points.

Both circles are displayed in red, while the original circle is displayed in blue.

## 3. Problem 2: Best-Fit Circle

### Finding the Circle
The purpose of this problem is to find a circle that fits the selected points as closely as possible.

First, the program calculates the average X and Y coordinates of all selected points. These values are used as the center reference to make the calculations easier.

Next, it creates a mathematical equation using the selected points. The equation is converted into a system of three linear equations.

### Solving the Equations
The program uses the Least Squares Method to find the circle that best matches the selected points. It then uses Gaussian Elimination with Partial Pivoting to solve the equations.

If the selected points are in a straight line, the system may not have a valid solution. In that case, the program displays a warning instead of performing an invalid calculation.

Finally, it calculates the circle's center and radius and produces an accurate circle on the screen.

## 4. Extra Credit: Best-Fit Ellipse
The extra-credit program finds an ellipse that fits the selected points.

It uses a general mathematical equation of an ellipse with six unknown values. The program creates a 6x6 matrix and uses the selected points to calculate the ellipse parameters.

At least five non-collinear points are required for the fitting process. The final result is the ellipse that best represents the given points.
