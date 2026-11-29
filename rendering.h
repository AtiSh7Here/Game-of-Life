
#ifndef RENDERING_H
#define RENDERING_H

#include "raylib.h"
#include "simulation.h"
#include <cmath>

// --------------------------------------------------
// Graphics settings
// --------------------------------------------------

const int THEME_COUNT = 4;

int currentTheme = 0;

float cellSize = 14.0f;

Color backgroundColor = { 7, 12, 24, 255 };
Color gridColor = { 23, 34, 52, 255 };

Color themeColors[THEME_COUNT] =
{
    { 40, 235, 210, 255 },  // Turquoise
    { 160, 105, 255, 255 }, // Purple
    { 100, 235, 140, 255 }, // Green
    { 255, 180, 75, 255 }   // Amber
};

Camera2D camera = { 0 };

bool showControls = true;

// --------------------------------------------------
// Initialize camera
// --------------------------------------------------
void initializeCamera(int screenWidth, int screenHeight)
{
    camera.target = {
        GRID_COLS * cellSize / 2.0f,
        GRID_ROWS * cellSize / 2.0f
    };

    camera.offset = {
        screenWidth / 2.0f,
        screenHeight / 2.0f
    };

    camera.rotation = 0.0f;
    camera.zoom = 0.75f;
}

// --------------------------------------------------
// Change color theme
// --------------------------------------------------
void changeTheme()
{
    currentTheme++;

    if (currentTheme >= THEME_COUNT)
        currentTheme = 0;
}

// --------------------------------------------------
// Get cell color
// --------------------------------------------------
Color getCellColor(float brightness)
{
    Color baseColor = themeColors[currentTheme];

    // Make brighter cells more intense
    Color darkColor = {
        (unsigned char)(baseColor.r * 0.30f),
        (unsigned char)(baseColor.g * 0.30f),
        (unsigned char)(baseColor.b * 0.30f),
        255
    };

    Color result;

    result.r = (unsigned char)(
        darkColor.r + (baseColor.r - darkColor.r) * brightness
    );

    result.g = (unsigned char)(
        darkColor.g + (baseColor.g - darkColor.g) * brightness
    );

    result.b = (unsigned char)(
        darkColor.b + (baseColor.b - darkColor.b) * brightness
    );

    result.a = 255;

    return result;
}

// --------------------------------------------------
// Draw the simulation grid
// --------------------------------------------------
void drawGrid()
{
    float worldWidth = GRID_COLS * cellSize;
    float worldHeight = GRID_ROWS * cellSize;

    // Draw a subtle background behind the world
    DrawRectangle(
        0, 0,
        (int)worldWidth,
        (int)worldHeight,
        backgroundColor
    );

    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            float brightness = visualGrid[row][col];

            float x = col * cellSize;
            float y = row * cellSize;

            if (brightness > 0.01f)
            {
                Color color = getCellColor(brightness);

                // Soft outer glow
                DrawRectangleRounded(
                    {
                        x - cellSize * 0.10f,
                        y - cellSize * 0.10f,
                        cellSize * 1.20f,
                        cellSize * 1.20f
                    },
                    0.35f,
                    4,
                    Fade(color, brightness * 0.16f)
                );

                // Main living cell
                DrawRectangleRounded(
                    {
                        x + cellSize * 0.12f,
                        y + cellSize * 0.12f,
                        cellSize * 0.76f,
                        cellSize * 0.76f
                    },
                    0.30f,
                    4,
                    Fade(color, brightness)
                );
            }

            // Subtle grid lines
            DrawRectangleLines(
                (int)x,
                (int)y,
                (int)cellSize,
                (int)cellSize,
                Fade(gridColor, 0.65f)
            );
        }
    }
}

// --------------------------------------------------
// Draw a small panel background
// --------------------------------------------------
void drawPanel(int x, int y, int width, int height)
{
    DrawRectangleRounded(
        {
            (float)x,
            (float)y,
            (float)width,
            (float)height
        },
        0.12f,
        8,
        Fade((Color){ 12, 20, 36, 255 }, 0.94f)
    );

    DrawRectangleRoundedLines(
        {
            (float)x,
            (float)y,
            (float)width,
            (float)height
        },
        0.12f,
        8,
        Fade((Color){ 90, 130, 165, 255 }, 0.22f)
    );
}

// --------------------------------------------------
// Draw main information panel
// --------------------------------------------------
void drawHUD(bool isRunning, float simulationSpeed)
{
    Color accent = themeColors[currentTheme];

    drawPanel(18, 18, 330, 145);

    DrawText(
        "CONWAY'S GAME OF LIFE",
        34, 31, 21, accent
    );

    DrawText(
        isRunning ? "RUNNING" : "PAUSED",
        34, 66, 16,
        isRunning ? GREEN : ORANGE
    );

    DrawText(
        TextFormat("GENERATION: %d", generation),
        34, 94, 16, RAYWHITE
    );

    DrawText(
        TextFormat("SPEED: %.1f GEN/SEC", simulationSpeed),
        34, 120, 16, RAYWHITE
    );

    drawPanel(18, 173, 330, 85);

    DrawText(
        TextFormat("LIVING CELLS: %d", livingCells),
        34, 188, 16, accent
    );

    DrawText(
        TextFormat("DEAD CELLS: %d", deadCells),
        34, 218, 16, LIGHTGRAY
    );

    // Theme indicator
    const char* themeNames[THEME_COUNT] =
    {
        "Turquoise", "Purple", "Green", "Amber"
    };

    DrawText(
        TextFormat("THEME: %s", themeNames[currentTheme]),
        34, 241, 14, LIGHTGRAY
    );
}

// --------------------------------------------------
// Draw controls guide
// --------------------------------------------------
void drawControlGuide(int screenWidth, int screenHeight)
{
    if (!showControls)
        return;

    int panelWidth = 440;
    int panelHeight = 110;

    int panelX = screenWidth - panelWidth - 18;
    int panelY = screenHeight - panelHeight - 18;

    drawPanel(panelX, panelY, panelWidth, panelHeight);

    DrawText("CONTROLS",
             panelX + 16, panelY + 12, 17, SKYBLUE);

    DrawText(
        "SPACE: Play/Pause    R: Random    C: Clear",
        panelX + 16, panelY + 40, 14, RAYWHITE
    );

    DrawText(
        "N: Step    Mouse: Draw/Erase    Wheel: Zoom",
        panelX + 16, panelY + 62, 14, RAYWHITE
    );

    DrawText(
        "Middle Mouse: Move    M: Theme    F: Fullscreen",
        panelX + 16, panelY + 84, 14, RAYWHITE
    );
}

// --------------------------------------------------
// Draw the complete interface
// --------------------------------------------------
void drawInterface(
    bool isRunning,
    float simulationSpeed,
    int screenWidth,
    int screenHeight
)
{
    drawHUD(isRunning, simulationSpeed);

    drawControlGuide(screenWidth, screenHeight);

    // Small guide toggle message
    DrawText(
        "H: Toggle Controls    +/-: Cell Size    [ ]: Density",
        18, screenHeight - 25, 14, LIGHTGRAY
    );
}

#endif
