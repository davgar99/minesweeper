#include <raylib.h>
#include <stdio.h>

#define GRID_SIZE 9
#define TILE_SIZE 16
#define SCALE 4
#define CELL (TILE_SIZE * SCALE)
#define MINE_COUNT 10

int mines[GRID_SIZE][GRID_SIZE] = {0};

int main(void)
{
    // Game window size will be the same size as the game board
    const int screenWidth = GRID_SIZE * CELL;
    const int screenHeight = GRID_SIZE * CELL;
    const char *gameTitle = "Minesweeper";
    const int gameFPS = 60;

    InitWindow(screenWidth, screenHeight, gameTitle);
    SetTargetFPS(gameFPS);

    Texture2D gridTexture = LoadTexture("assets/open.png");
    Texture2D mineTexture = LoadTexture("assets/mine.png");
    Texture2D mineExplodedTexture = LoadTexture("assets/exploded.png");

    // Mines will be placed at random while keeping count of placed mines to avoid overlapping mines
    int minesPlaced = 0;

    while (minesPlaced < MINE_COUNT)
    {
        int row = GetRandomValue(0, GRID_SIZE - 1);
        int column = GetRandomValue(0, GRID_SIZE - 1);

        if (mines[row][column] == 0)
        {
            mines[row][column] = 1;
            minesPlaced++;
        }
    }

    bool gameOver = false;

    // Main game loop
    while (!WindowShouldClose())
    {
        if (!gameOver && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            int row = GetMouseY() / CELL;
            int column = GetMouseX() / CELL;

            if (mines[row][column] == 1)
            {
                mines[row][column] = 2;
                gameOver = true;
            }
        }
        BeginDrawing();

            ClearBackground(RAYWHITE);

            // Draw grid and place textures accordingly
            for (int row = 0; row < GRID_SIZE; row++)
            {
                for (int column = 0; column < GRID_SIZE; column++)
                {
                    Vector2 position = {column * CELL, row * CELL};

                    if (mines[row][column] == 1)
                    {
                      DrawTextureEx(mineTexture, position, 0.0f, SCALE, WHITE);
                    }
                    else if (mines[row][column] == 2)
                    {
                      DrawTextureEx(mineExplodedTexture, position, 0.0f, SCALE, WHITE);
                    }
                    else
                    {
                        DrawTextureEx(gridTexture, position, 0.0f, SCALE, WHITE);
                    }
                }
            }

        EndDrawing();
    }

    // Always make sure to unload assets once the game closes
    UnloadTexture(gridTexture);
    UnloadTexture(mineTexture);
    UnloadTexture(mineExplodedTexture);
    CloseWindow();

    return 0;

}
