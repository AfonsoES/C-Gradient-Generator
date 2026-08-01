/*
///////////////////////////////////////////////////
 By: AfonsoES 31/07/2026
 With Raylib
///////////////////////////////////////////////////
*/

#include <stdlib.h>
#include <time.h>

#include "raylib.h"
// by Jeffery Myers is marked with CC0 1.0.
// To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/
#include "resource_dir.h"

/////////////////////// SETTINGS ///////////////////////

// Use an odd number up to 1001 for the smoothest gradients.
#define MAP_SIZE 1001

// If true (1), generates a gradient from a random color to black.
// If false (0), generates a gradient between four random corner colors.
#define COLOR_TO_BLACK_GR 1

// Automatically adjust the cell size depending on the gradient mode.
const int CELL_SIZE = COLOR_TO_BLACK_GR ? (1000 / MAP_SIZE) : (1000 / (MAP_SIZE - 1));

// Distance between the randomly generated control points.
//
// This is always (MAP_SIZE - 1), never the raw MAP_SIZE.
// RANDOM_DISTANCE is used as the denominator for tx/ty (the interpolation
// weight) below. If COLOR_TO_BLACK_GR is enabled and this were left as the
// raw MAP_SIZE (no -1), tx/ty would never reach exactly 1.0 at the last
// row/column of the map. That means the outer edge would end up as a color
// very close to black, but never pure black. Subtracting 1 makes the last
// pixel land exactly on t = 1.0, so the edge reaches true black as intended.
const int RANDOM_DISTANCE = MAP_SIZE - 1;

int MapR[MAP_SIZE][MAP_SIZE]; // Stores the red channel.
int MapG[MAP_SIZE][MAP_SIZE]; // Stores the green channel.
int MapB[MAP_SIZE][MAP_SIZE]; // Stores the blue channel.

// LERP function that interpolates between a and b.
// Example: a = 10, b = 0, t = 0.5 -> result = 5
float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

// Gradient generation function.
void Gradient()
{
    // Generate the initial random points used for interpolation.
    for (int x = 0; x < MAP_SIZE; x += RANDOM_DISTANCE)
    {
        for (int y = 0; y < MAP_SIZE; y += RANDOM_DISTANCE)
        {
            MapR[x][y] = rand() % 256;
            MapG[x][y] = rand() % 256;
            MapB[x][y] = rand() % 256;
        }
    }

    for (int x = 0; x < MAP_SIZE; x++)
    {
        // Get the two surrounding control points on the X axis.
        int x0 = (x / RANDOM_DISTANCE) * RANDOM_DISTANCE;
        int x1 = x0 + RANDOM_DISTANCE;
        if (x1 >= MAP_SIZE) x1 = MAP_SIZE - 1;
        float tx = (float)(x - x0) / (float)RANDOM_DISTANCE;

        for (int y = 0; y < MAP_SIZE; y++)
        {
            // Get the two surrounding control points on the Y axis.
            int y0 = (y / RANDOM_DISTANCE) * RANDOM_DISTANCE;
            int y1 = y0 + RANDOM_DISTANCE;
            if (y1 >= MAP_SIZE) y1 = MAP_SIZE - 1;
            float ty = (float)(y - y0) / (float)RANDOM_DISTANCE;

            // Interpolate each color channel independently.
            float R = lerp(
                lerp(MapR[x0][y0], MapR[x1][y0], tx),
                lerp(MapR[x0][y1], MapR[x1][y1], tx), ty);

            float G = lerp(
                lerp(MapG[x0][y0], MapG[x1][y0], tx),
                lerp(MapG[x0][y1], MapG[x1][y1], tx), ty);

            float B = lerp(
                lerp(MapB[x0][y0], MapB[x1][y0], tx),
                lerp(MapB[x0][y1], MapB[x1][y1], tx), ty);

            // Store the interpolated values.
            MapR[x][y] = (int)(R + 0.5f);
            MapG[x][y] = (int)(G + 0.5f);
            MapB[x][y] = (int)(B + 0.5f);
        }
    }
}

int main()
{
    // Seed the random number generator.
    srand(time(0));

    // Tell the window to use vsync and work on high DPI displays
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

    // Create the window and OpenGL context
    InitWindow(1000, 1000, "Test");

    // Utility function from resource_dir.h to find the resources folder
    // and set it as the current working directory so we can load from it
    SearchAndSetResourceDir("resources");

    // Generate the initial gradient.
    Gradient();

    // Main game loop.
    while (!WindowShouldClose()) // run the loop until the user presses ESCAPE or presses the Close button on the window
    {
        // drawing
        BeginDrawing();
        ClearBackground(BLACK);

        // Draw every pixel.
        for (int x = 0; x < MAP_SIZE; x++)
        {
            for (int y = 0; y < MAP_SIZE; y++)
            {
                Color myColor = {
                    (unsigned char)MapR[x][y],
                    (unsigned char)MapG[x][y],
                    (unsigned char)MapB[x][y],
                    255
                };
                DrawRectangle(x * CELL_SIZE, y * CELL_SIZE, CELL_SIZE, CELL_SIZE, myColor);
            }
        }

        // Generate a new gradient when Enter is pressed.
        if (IsKeyPressed(KEY_ENTER))
        {
            // Center the text on the screen.
            const char* text = "LOADING...";
            int fontSize = 50;
            int textWidth = MeasureText(text, fontSize);

            // Draw the text.
            DrawText(
                text,
                (GetScreenWidth() - textWidth) / 2,
                (GetScreenHeight() - fontSize) / 2,
                fontSize, WHITE);

            // Generate a new gradient.
            Gradient();
        }

        EndDrawing();
    }

    // destroy the window and cleanup the OpenGL context
    CloseWindow();
    return 0;
}