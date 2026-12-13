#include <raylib.h>

#define GRID_SIZE 9
#define TILE_SIZE 16
#define SCALE 4
#define CELL (TILE_SIZE * SCALE)
#define MINE_COUNT 10

int mines[GRID_SIZE][GRID_SIZE] = {0};
int numbers[GRID_SIZE][GRID_SIZE] = {0};

void drawGameBoard(Texture2D gridTexture, Texture2D mineTexture, Texture2D mineExplodedTexture, Texture2D numberTextures[])
{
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
            else if (numbers[row][column] > 0)
            {
                DrawTextureEx(numberTextures[numbers[row][column]], position, 0.0f, SCALE, WHITE);
            }
            else
            {
                DrawTextureEx(gridTexture, position, 0.0f, SCALE, WHITE);
            }
        }
    }
}

// Count the number of mines around a given cell
int countMinesAround(int row, int column)
{
    int count = 0;

    for (int rowOffset = -1; rowOffset <= 1; rowOffset++)
    {
        for (int columnOffset = -1; columnOffset <= 1; columnOffset++)
        {
            int newRow = row + rowOffset;
            int newColumn = column + columnOffset;

            if (newRow >= 0 && newRow < GRID_SIZE && newColumn >= 0 && newColumn < GRID_SIZE)
            {
                if (mines[newRow][newColumn] == 1)
                {
                    count++;
                }
            }
        }
    }
    return count;
}

void fillNumbers(void)
{
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int column = 0; column < GRID_SIZE; column++)
        {
            if (mines[row][column] == 0)
            {
                numbers[row][column] = countMinesAround(row, column);
            }
        }
    }
}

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
    Texture2D numberTextures[9] = {
        [1] = LoadTexture("assets/num_1.png"),
        [2] = LoadTexture("assets/num_2.png"),
        [3] = LoadTexture("assets/num_3.png"),
        [4] = LoadTexture("assets/num_4.png"),
        [5] = LoadTexture("assets/num_5.png"),
        [6] = LoadTexture("assets/num_6.png"),
        [7] = LoadTexture("assets/num_7.png"),
        [8] = LoadTexture("assets/num_8.png")};

    bool gameOver = false;
    bool firstClick = true;

    // Main game loop
    while (!WindowShouldClose())
    {
        // Check if player clicked on a mine and then enter game over
        if (!gameOver && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            int clickRow = GetMouseY() / CELL;
            int clickColumn = GetMouseX() / CELL;

            // First click is always safe, so we will place mines after the first click
            if (firstClick)
            {
                // Mines will be placed at random while keeping count of placed mines to avoid overlapping mines
                int minesPlaced = 0;

                while (minesPlaced < MINE_COUNT)
                {
                    int row = GetRandomValue(0, GRID_SIZE - 1);
                    int column = GetRandomValue(0, GRID_SIZE - 1);

                    if (mines[row][column] == 0 && !(row == clickRow && column == clickColumn))
                    {
                        mines[row][column] = 1;
                        minesPlaced++;
                    }
                }
                fillNumbers();
                firstClick = false;
            }

            if (mines[clickRow][clickColumn] == 1)
            {
                mines[clickRow][clickColumn] = 2;
                gameOver = true;
            }
        }
        BeginDrawing();

        ClearBackground(RAYWHITE);

        drawGameBoard(gridTexture, mineTexture, mineExplodedTexture, numberTextures);

        EndDrawing();
    }

    // Always make sure to unload assets once the game closes
    UnloadTexture(gridTexture);
    UnloadTexture(mineTexture);
    UnloadTexture(mineExplodedTexture);
    for (int i = 1; i <= 8; i++)
    {
        UnloadTexture(numberTextures[i]);
    }
    CloseWindow();

    return 0;
}
