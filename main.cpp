
#include "raylib.h"
#include "simulation.h"
#include "rendering.h"

#include <cstdlib>
#include <ctime>
#include <cmath>

// --------------------------------------------------
// Main settings
// --------------------------------------------------

bool isRunning = true;

float simulationSpeed = 5.0f; // Generations per second
float simulationTimer = 0.0f;

int screenWidth;
int screenHeight;

// --------------------------------------------------
// Update screen and camera after resizing
// --------------------------------------------------

void updateScreenSize()
{
    screenWidth = GetScreenWidth();
    screenHeight = GetScreenHeight();

    camera.offset = Vector2{
        screenWidth / 2.0f,
        screenHeight / 2.0f
    };
}

// --------------------------------------------------
// Handle camera movement and zoom
// --------------------------------------------------

void handleCamera()
{
    // Zoom using mouse wheel
    float wheel = GetMouseWheelMove();

    if (wheel != 0.0f)
    {
        camera.zoom += wheel * 0.12f;

        if (camera.zoom < 0.15f)
            camera.zoom = 0.15f;

        if (camera.zoom > 5.0f)
            camera.zoom = 5.0f;
    }

    // Move camera using middle mouse button
    if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE))
    {
        Vector2 movement = GetMouseDelta();

        camera.target.x -= movement.x / camera.zoom;
        camera.target.y -= movement.y / camera.zoom;
    }
}

// --------------------------------------------------
// Handle mouse drawing
// --------------------------------------------------

void handleMouse()
{
    Vector2 mouse = GetMousePosition();

    // Convert screen coordinates into world coordinates
    Vector2 world = GetScreenToWorld2D(mouse, camera);

    int col = static_cast<int>(floorf(world.x / cellSize));
    int row = static_cast<int>(floorf(world.y / cellSize));

    if (row < 0 || row >= GRID_ROWS ||
        col < 0 || col >= GRID_COLS)
        return;

    // Create living cells
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        setCell(row, col, 1);

    // Remove living cells
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
        setCell(row, col, 0);
}

// --------------------------------------------------
// Handle keyboard controls
// --------------------------------------------------

void handleKeyboard()
{
    // Play / Pause
    if (IsKeyPressed(KEY_SPACE))
        isRunning = !isRunning;

    // Randomize
    if (IsKeyPressed(KEY_R))
    {
        randomizeGrid();
        simulationTimer = 0.0f;
    }

    // Clear
    if (IsKeyPressed(KEY_C))
    {
        clearGrid();
        isRunning = false;
        simulationTimer = 0.0f;
    }

    // Advance exactly one generation
    if (IsKeyPressed(KEY_N))
    {
        updateGrid();
        simulationTimer = 0.0f;
    }

    // Change simulation speed
    if (IsKeyPressed(KEY_UP))
        simulationSpeed += 1.0f;

    if (IsKeyPressed(KEY_DOWN))
        simulationSpeed -= 1.0f;

    if (simulationSpeed < 1.0f)
        simulationSpeed = 1.0f;

    if (simulationSpeed > 30.0f)
        simulationSpeed = 30.0f;

    // Change theme
    if (IsKeyPressed(KEY_M))
        changeTheme();

    // Show / hide controls
    if (IsKeyPressed(KEY_H))
        showControls = !showControls;

    // Adjust random population density
    if (IsKeyPressed(KEY_RIGHT_BRACKET))
        randomDensity += 0.05f;

    if (IsKeyPressed(KEY_LEFT_BRACKET))
        randomDensity -= 0.05f;

    if (randomDensity < 0.05f)
        randomDensity = 0.05f;

    if (randomDensity > 0.95f)
        randomDensity = 0.95f;

    // Adjust cell size
    if (IsKeyPressed(KEY_EQUAL))
    {
        cellSize += 1.0f;

        camera.target = Vector2{
            GRID_COLS * cellSize / 2.0f,
            GRID_ROWS * cellSize / 2.0f
        };
    }

    if (IsKeyPressed(KEY_MINUS))
    {
        cellSize -= 1.0f;

        if (cellSize < 5.0f)
            cellSize = 5.0f;

        camera.target = Vector2{
            GRID_COLS * cellSize / 2.0f,
            GRID_ROWS * cellSize / 2.0f
        };
    }

    // Toggle fullscreen
    if (IsKeyPressed(KEY_F))
    {
        ToggleFullscreen();
        updateScreenSize();
    }
}

// --------------------------------------------------
// Main program
// --------------------------------------------------

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    // Initialize Raylib
    InitWindow(1280, 800, "Conway's Game of Life");

    ToggleFullscreen();

    SetTargetFPS(60);

    updateScreenSize();

    // Initialize camera
    initializeCamera(screenWidth, screenHeight);

    // Create initial random world
    randomizeGrid();

    // Main loop
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        // ==========================================
        // INPUT
        // ==========================================

        handleKeyboard();

        handleCamera();

        handleMouse();

        // ==========================================
        // SIMULATION
        // ==========================================

        if (isRunning)
        {
            simulationTimer += deltaTime;

            float interval = 1.0f / simulationSpeed;

            // Allow several updates if the frame is delayed
            int updates = 0;

            while (simulationTimer >= interval && updates < 5)
            {
                updateGrid();

                simulationTimer -= interval;
                updates++;
            }

            // Prevent excessive catch-up after a long delay
            if (updates == 5 && simulationTimer >= interval)
                simulationTimer = 0.0f;
        }

        // Update only the visual animation
        updateVisualGrid(deltaTime);

        // ==========================================
        // DRAWING
        // ==========================================

        BeginDrawing();

        ClearBackground(backgroundColor);

        // Draw the world using the camera
        BeginMode2D(camera);

        drawGrid();

        EndMode2D();

        // Draw interface outside the camera
        drawInterface(
            isRunning,
            simulationSpeed,
            screenWidth,
            screenHeight
        );

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
