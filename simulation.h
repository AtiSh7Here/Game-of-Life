
#ifndef SIMULATION_H
#define SIMULATION_H

#include <cstdlib>

// Grid dimensions
const int GRID_ROWS = 120;
const int GRID_COLS = 160;

// Simulation data
int grid[GRID_ROWS][GRID_COLS] = {};
int nextGrid[GRID_ROWS][GRID_COLS] = {};

// Visual values are separate from the simulation
float visualGrid[GRID_ROWS][GRID_COLS] = {};

int generation = 0;
int livingCells = 0;
int deadCells = GRID_ROWS * GRID_COLS;

float randomDensity = 0.30f;

// --------------------------------------------------
// Clear the world
// --------------------------------------------------
void clearGrid()
{
    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            grid[row][col] = 0;
            nextGrid[row][col] = 0;
            visualGrid[row][col] = 0.0f;
        }
    }

    generation = 0;
    livingCells = 0;
    deadCells = GRID_ROWS * GRID_COLS;
}

// --------------------------------------------------
// Randomize the grid
// --------------------------------------------------
void randomizeGrid()
{
    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            float randomValue = static_cast<float>(rand()) / RAND_MAX;

            if (randomValue < randomDensity)
                grid[row][col] = 1;
            else
                grid[row][col] = 0;

            nextGrid[row][col] = 0;

            // Start the visual animation at the correct value
            visualGrid[row][col] = static_cast<float>(grid[row][col]);
        }
    }

    generation = 0;
}

// --------------------------------------------------
// Count living neighbors
// --------------------------------------------------
int countNeighbors(int row, int col)
{
    int neighbors = 0;

    for (int y = -1; y <= 1; y++)
    {
        for (int x = -1; x <= 1; x++)
        {
            // Do not count the cell itself
            if (x == 0 && y == 0)
                continue;

            int neighborRow = row + y;
            int neighborCol = col + x;

            // Check grid boundaries
            if (neighborRow >= 0 && neighborRow < GRID_ROWS &&
                neighborCol >= 0 && neighborCol < GRID_COLS)
            {
                neighbors += grid[neighborRow][neighborCol];
            }
        }
    }

    return neighbors;
}

// --------------------------------------------------
// Apply Conway's four rules
// --------------------------------------------------
void updateGrid()
{
    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            int neighbors = countNeighbors(row, col);

            if (grid[row][col] == 1)
            {
                // Living cell survives with 2 or 3 neighbors
                if (neighbors == 2 || neighbors == 3)
                    nextGrid[row][col] = 1;
                else
                    nextGrid[row][col] = 0;
            }
            else
            {
                // Dead cell becomes alive with exactly 3 neighbors
                if (neighbors == 3)
                    nextGrid[row][col] = 1;
                else
                    nextGrid[row][col] = 0;
            }
        }
    }

    // Copy the next generation into the current grid
    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            grid[row][col] = nextGrid[row][col];
        }
    }

    generation++;
}

// --------------------------------------------------
// Count living and dead cells
// --------------------------------------------------
void countPopulation()
{
    livingCells = 0;

    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            if (grid[row][col] == 1)
                livingCells++;
        }
    }

    deadCells = GRID_ROWS * GRID_COLS - livingCells;
}

// --------------------------------------------------
// Smooth visual appearance and disappearance
// --------------------------------------------------
void updateVisualGrid(float deltaTime)
{
    float animationSpeed = 12.0f;
    float amount = animationSpeed * deltaTime;

    if (amount > 1.0f)
        amount = 1.0f;

    for (int row = 0; row < GRID_ROWS; row++)
    {
        for (int col = 0; col < GRID_COLS; col++)
        {
            float target = static_cast<float>(grid[row][col]);

            visualGrid[row][col] +=
                (target - visualGrid[row][col]) * amount;
        }
    }
}

// --------------------------------------------------
// Create or remove a cell
// --------------------------------------------------
void setCell(int row, int col, int state)
{
    if (row < 0 || row >= GRID_ROWS ||
        col < 0 || col >= GRID_COLS)
        return;

    grid[row][col] = state;
    countPopulation();
}

#endif
