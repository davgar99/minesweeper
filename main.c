#include <raylib.h>

#define GRID_SIZE 9
#define TILE_SIZE 16
#define SCALE 4
#define CELL (TILE_SIZE * SCALE)
#define MINE_COUNT 10

int mines[GRID_SIZE][GRID_SIZE] = {0};
int numbers[GRID_SIZE][GRID_SIZE] = {0};
int revealedTiles[GRID_SIZE][GRID_SIZE] = {0};
int flaggedTiles[GRID_SIZE][GRID_SIZE] = {0};

void drawGameBoard(Texture2D hoverTile, Texture2D hiddenTile, Texture2D openTile, Texture2D flagTile, Texture2D mineTile, Texture2D mineExplodedTile, Texture2D numberTile[])
{
    int hoverRow = GetMouseY() / CELL;
    int hoverColumn = GetMouseX() / CELL;

    // Draw grid and place textures accordingly
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int column = 0; column < GRID_SIZE; column++)
        {
            Vector2 position = {column * CELL, row * CELL};

            if (revealedTiles[row][column] == 0)
            {
                if (flaggedTiles[row][column] == 1)
                {
                    DrawTextureEx(flagTile, position, 0.0f, SCALE, WHITE);
                }
                else if (row == hoverRow && column == hoverColumn)
                {
                    DrawTextureEx(hoverTile, position, 0.0f, SCALE, WHITE);
                }
                else
                {
                    DrawTextureEx(hiddenTile, position, 0.0f, SCALE, WHITE);
                }
            }
            else if (mines[row][column] == 1)
            {
                DrawTextureEx(mineTile, position, 0.0f, SCALE, WHITE);
            }
            else if (mines[row][column] == 2)
            {
                DrawTextureEx(mineExplodedTile, position, 0.0f, SCALE, WHITE);
            }
            else if (numbers[row][column] > 0)
            {
                DrawTextureEx(numberTile[numbers[row][column]], position, 0.0f, SCALE, WHITE);
            }
            else
            {
                DrawTextureEx(openTile, position, 0.0f, SCALE, WHITE);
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

// Fill the numbers array with the count of adjacent mines for each cell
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

// Reveal all open tiles recursively when the player clicks on a tile with no adjacent mines
void revealOpenTiles(int row, int column)
{
    if (row < 0 || row >= GRID_SIZE || column < 0 || column >= GRID_SIZE)
    {
        return;
    }
    if (revealedTiles[row][column] == 1)
    {
        return;
    }
    if (flaggedTiles[row][column] == 1)
    {
        return;
    }
    revealedTiles[row][column] = 1;
    if (numbers[row][column] == 0 && mines[row][column] == 0)
    {
        for (int rowOffset = -1; rowOffset <= 1; rowOffset++)
        {
            for (int columnOffset = -1; columnOffset <= 1; columnOffset++)
            {
                revealOpenTiles(row + rowOffset, column + columnOffset);
            }
        }
    }
}

// Reveal all mines on the board when the player clicks on a mine and loses the game
void revealAllMines(void)
{
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int column = 0; column < GRID_SIZE; column++)
        {
            if (mines[row][column] == 1)
            {
                revealedTiles[row][column] = 1;
            }
        }
    }
}

// Check if all non-mine tiles have been revealed
bool checkWinCondition(void)
{
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int column = 0; column < GRID_SIZE; column++)
        {
            if (mines[row][column] == 0 && revealedTiles[row][column] == 0)
            {
                return false;
            }
        }
    }
    return true;
}

int main(void)
{
    // Game window size will be the same size as the game board
    const int screenWidth = GRID_SIZE * CELL;
    const int screenHeight = GRID_SIZE * CELL;
    const char *const gameTitle = "Minesweeper";
    const int gameFPS = 60;

    InitWindow(screenWidth, screenHeight, gameTitle);
    SetTargetFPS(gameFPS);

    Texture2D hoverTile = LoadTexture("assets/hover.png");
    Texture2D hiddenTile = LoadTexture("assets/hidden.png");
    Texture2D openTile = LoadTexture("assets/open.png");
    Texture2D flagTile = LoadTexture("assets/flag.png");
    Texture2D mineTile = LoadTexture("assets/mine.png");
    Texture2D mineExplodedTile = LoadTexture("assets/exploded.png");
    Texture2D numberTile[9] = {
        [1] = LoadTexture("assets/num_1.png"),
        [2] = LoadTexture("assets/num_2.png"),
        [3] = LoadTexture("assets/num_3.png"),
        [4] = LoadTexture("assets/num_4.png"),
        [5] = LoadTexture("assets/num_5.png"),
        [6] = LoadTexture("assets/num_6.png"),
        [7] = LoadTexture("assets/num_7.png"),
        [8] = LoadTexture("assets/num_8.png")};

    bool gameOver = false;
    bool gameWon = false;
    bool firstClick = true;

    // Main game loop
    while (!WindowShouldClose())
    {
        // Check if player clicked on a mine and then enter game over
        if (!gameOver && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            int clickRow = GetMouseY() / CELL;
            int clickColumn = GetMouseX() / CELL;

            if (flaggedTiles[clickRow][clickColumn] == 0)
            {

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
                revealOpenTiles(clickRow, clickColumn);

                if (mines[clickRow][clickColumn] == 1)
                {
                    mines[clickRow][clickColumn] = 2;
                    revealAllMines();
                    gameOver = true;
                }
            }

            if (!gameOver && checkWinCondition())
            {
                gameOver = true;
                gameWon = true;
            }
        }
        if (!gameOver && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
        {
            int clickRow = GetMouseY() / CELL;
            int clickColumn = GetMouseX() / CELL;

            if (revealedTiles[clickRow][clickColumn] == 0)
            {
                flaggedTiles[clickRow][clickColumn] = !flaggedTiles[clickRow][clickColumn];
            }
        }
        BeginDrawing();

        ClearBackground(RAYWHITE);

        drawGameBoard(hoverTile, hiddenTile, openTile, flagTile, mineTile, mineExplodedTile, numberTile);

        EndDrawing();
    }

    // Always make sure to unload assets once the game closes
    UnloadTexture(hoverTile);
    UnloadTexture(hiddenTile);
    UnloadTexture(openTile);
    UnloadTexture(flagTile);
    UnloadTexture(mineTile);
    UnloadTexture(mineExplodedTile);
    for (int i = 1; i <= 8; i++)
    {
        UnloadTexture(numberTile[i]);
    }
    CloseWindow();

    return 0;
}
