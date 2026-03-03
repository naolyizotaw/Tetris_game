#include <raylib.h>
#include <iostream>

using namespace std;

enum Block
{
    BarBlock,
    BoxBlock,
    TBlock,
    LBlock,
    JBlock,
    ZBlock,
    SBlock
};
enum Orientation
{
    Up,
    Right,
    Down,
    Left
};

const int BOARD_WIDTH = 300;
const int BOARD_HEIGHT = 600;
const int ROWS = 20;
const int COLS = 10;
const int CELL_WIDTH = BOARD_WIDTH / COLS;
const int CELL_HEIGHT = BOARD_HEIGHT / ROWS;

const int INFO_AREA_WIDTH = 250;

const Color GRID_LINE_COLOR = LIGHTGRAY;
const Color WINDOW_BG_COLOR = WHITE;
const Color LOCKED_CELL_COLOR = DARKGRAY;
Color blockColors[7] = {SKYBLUE, YELLOW, PURPLE, ORANGE, BLUE, RED, GREEN};

// minor stuff
float fallDelay = 0;

// struct activeblock
struct ActiveBlock
{
    Block block;
    Orientation orientation;
    int x, y;
    Color color;
};

int cellInfo[ROWS][COLS];

void initCells();

void spawnBlock(ActiveBlock &activeBlock);
int findMiddle(Block block, Orientation orientation);

Block chooseRandomBlock();
Orientation chooseRandomOrientation();

void drawGrid();
void playGame(ActiveBlock &activeBlock);

// Draw prototype
void drawActiveBlock(ActiveBlock activeBlock);
void drawBarBlock(ActiveBlock activeBlock);
void drawBoxBlock(ActiveBlock activeBlock);
void drawTBlock(ActiveBlock activeBlock);
void drawLBlock(ActiveBlock activeBlock);
void drawJBlock(ActiveBlock activeBlock);
void drawZBlock(ActiveBlock activeBlock);
void drawSBlock(ActiveBlock activeBlock);

// Can go donw proto
bool canBlockGoDown(ActiveBlock activeBlock);
bool canBarGoDown(ActiveBlock activeBlock);
bool canBoxGoDown(ActiveBlock activeBlock);
bool canTGoDown(ActiveBlock activeBlock);
bool canLGoDown(ActiveBlock activeBlock);
bool canJGoDown(ActiveBlock activeBlock);
bool canZGoDown(ActiveBlock activeBlock);
bool canSGoDown(ActiveBlock activeBlock);

// lock blocks
void lockActiveBlock(ActiveBlock activeBlock);
void lockBarBlock(ActiveBlock activeBlock);
void lockBoxBlock(ActiveBlock activeBlock);
void lockTBlock(ActiveBlock activeBlock);
void lockLBlock(ActiveBlock activeBlock);
void lockJBlock(ActiveBlock activeBlock);
void lockZBlock(ActiveBlock activeBlock);
void lockSBlock(ActiveBlock activeBlock);
void drawLockedCells(); // drawing the locked cells

// can go left proto
bool canBlockGoLeft(ActiveBlock activeBlock);
bool canBarGoLeft(ActiveBlock activeBlock);
bool canBoxGoLeft(ActiveBlock activeBlock);
bool canTGoLeft(ActiveBlock activeBlock);
bool canLGoLeft(ActiveBlock activeBlock);
bool canJGoLeft(ActiveBlock activeBlock);
bool canZGoLeft(ActiveBlock activeBlock);
bool canSGoLeft(ActiveBlock activeBlock);

// can go right proto
bool canBlockGoRight(ActiveBlock activeBlock);
bool canBarGoRight(ActiveBlock activeBlock);
bool canBoxGoRight(ActiveBlock activeBlock);
bool canTGoRight(ActiveBlock activeBlock);
bool canLGoRight(ActiveBlock activeBlock);
bool canJGoRight(ActiveBlock activeBlock);
bool canZGoRight(ActiveBlock activeBlock);
bool canSGoRight(ActiveBlock activeBlock);

// can rotate proto
bool canBlockRotate(ActiveBlock activeBlock);
bool canBarRotate(ActiveBlock activeBlock);
bool canBoxRotate(ActiveBlock activeBlock);
bool canTRotate(ActiveBlock activeBlock);
bool canLRotate(ActiveBlock activeBlock);
bool canJRotate(ActiveBlock activeBlock);
bool canZRotate(ActiveBlock activeBlock);
bool canSRotate(ActiveBlock activeBlock);
void rotateBlock(ActiveBlock &activeBlock); // rotate block function

// gameover and line clearance proto
void clearLines();
bool isGameOver = false;
int totalLines = 0;
int score = 0;
bool gameOver(ActiveBlock activeBlock);
void drawInfoArea();
void resetGame(ActiveBlock &activeBlock);

// Main Function
int main()
{

    InitWindow(BOARD_WIDTH + INFO_AREA_WIDTH, BOARD_HEIGHT, "Tetris");
    SetTargetFPS(60);
    initCells();
    ActiveBlock activeBlock;
    spawnBlock(activeBlock);

    while (!WindowShouldClose())
    {

        BeginDrawing();
        ClearBackground(WINDOW_BG_COLOR);
        drawGrid();
        if (!isGameOver)
        {
            playGame(activeBlock);
        }
        else
        {
            DrawText("Game Over!", BOARD_WIDTH / 2 - 40, BOARD_HEIGHT / 2 - 10, 20, RED);
            DrawText("Press P to playagin:", 50, BOARD_HEIGHT / 2 + 10, 20, RED);
            if (IsKeyPressed(KEY_P))
            {
                resetGame(activeBlock);
            }
        }
        drawInfoArea();
        EndDrawing();
    };
    CloseWindow();
};

void initCells()
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            cellInfo[row][col] = 0;
            cout << cellInfo[row][col] << " ";
        }
        cout << endl;
    }
}

void spawnBlock(ActiveBlock &activeBlock)
{
    activeBlock.block = chooseRandomBlock();
    activeBlock.orientation = chooseRandomOrientation();
    activeBlock.x = findMiddle(activeBlock.block, activeBlock.orientation);
    activeBlock.y = 0;
    activeBlock.color = blockColors[activeBlock.block];

    if (gameOver(activeBlock))
    {
        isGameOver = true;
    };
};

// Middle find for the block
int findMiddle(Block block, Orientation orientation)
{
    switch (block)
    {
    case BarBlock:
        if (orientation == Up || orientation == Down)
        {
            return COLS / 2;
        }
        else
        {
            return (COLS / 2) - 2;
        }
        break;
    case BoxBlock:
        return (COLS / 2) - 1;
    case TBlock:
        return (COLS / 2) - 1;
    case LBlock:
        return (COLS / 2) - 1;
    case JBlock:
        return (COLS / 2) - 1;
    case ZBlock:
        return (COLS / 2) - 1;
    case SBlock:
        return (COLS / 2) - 1;
    }
    return COLS / 2;
}

// random generation funtion for block and orientation

Block chooseRandomBlock()
{
    // return BarBlock;
    return Block(GetRandomValue(BarBlock, SBlock));
};

Orientation chooseRandomOrientation()
{
    return Orientation(GetRandomValue(Up, Left));
};

// draw the grids

void drawGrid()
{
    int verticalLineStart = 0;
    int horizontalLineStart = 0;
    for (int row = 0; row <= ROWS; row++)
    {
        DrawLine(horizontalLineStart, row * CELL_HEIGHT, BOARD_WIDTH, row * CELL_HEIGHT, GRID_LINE_COLOR);
    };
    for (int col = 0; col <= COLS; col++)
    {
        DrawLine(col * CELL_WIDTH, verticalLineStart, col * CELL_WIDTH, BOARD_HEIGHT, GRID_LINE_COLOR);
    }
};

// playgames
void playGame(ActiveBlock &activeBlock)
{
    drawActiveBlock(activeBlock);
    drawLockedCells();

    float gameSpeed = 0.2;
    fallDelay += GetFrameTime();

    if (fallDelay > gameSpeed)
    {
        if (canBlockGoDown(activeBlock))
        {
            activeBlock.y++;
            fallDelay = 0;
        }
        else
        {
            lockActiveBlock(activeBlock);
            clearLines();
            spawnBlock(activeBlock);
            if (isGameOver)
            {
                return;
            }
        }
    }

    if (IsKeyPressed(KEY_UP))
    {
        if (canBlockRotate(activeBlock))
        {
            rotateBlock(activeBlock);
        }
    }

    if (IsKeyPressed(KEY_LEFT))
    {
        if (canBlockGoLeft(activeBlock))
        {
            activeBlock.x--;
        }
    }

    if (IsKeyPressed(KEY_RIGHT))
    {
        if (canBlockGoRight(activeBlock))
        {
            activeBlock.x++;
        }
    }
};

// Drawing the blocks

void drawActiveBlock(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        drawBarBlock(activeBlock);
        break;
    case BoxBlock:
        drawBoxBlock(activeBlock);
        break;
    case TBlock:
        drawTBlock(activeBlock);
        break;
    case LBlock:
        drawLBlock(activeBlock);
        break;
    case JBlock:
        drawJBlock(activeBlock);
        break;
    case ZBlock:
        drawZBlock(activeBlock);
        break;
    case SBlock:
        drawSBlock(activeBlock);
        break;
    };
};

void drawBarBlock(ActiveBlock activeBlock)
{
    int barCells = 4;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int y = 0; y < barCells; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        for (int x = 0; x < barCells; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y * CELL_HEIGHT), CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    };
};

void drawBoxBlock(ActiveBlock activeBlock)
{
    for (int y = 0; y < 2; y++)
    {
        for (int x = 0; x < 2; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawTBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        for (int x = 0; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Right)
    {
        for (int y = 0; y < 3; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Down)
    {
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int x = 0; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int y = 0; y < 3; y++)
        {
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
};

void drawLBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < 3; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Right)
    {
        for (int x = 0; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else if (activeBlock.orientation == Down)
    {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int y = 0; y < 3; y++)
        {
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int x = 0; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawJBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int y = 0; y < 3; y++)
        {
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else if (activeBlock.orientation == Right)
    {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for (int x = 0; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < 3; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else
    {
        for (int x = 0; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
};

void drawZBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < 2; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int x = 1; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        for (int y = 0; y < 2; y++)
        {
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int y = 1; y < 3; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawSBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < 2; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int x = 1; x < 3; x++)
        {
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else
    {
        for (int y = 0; y < 2; y++)
        {
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
        for (int y = 1; y < 3; y++)
        {
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

// can block go down

bool canBlockGoDown(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarGoDown(activeBlock);
    case BoxBlock:
        return canBoxGoDown(activeBlock);
    case TBlock:
        return canTGoDown(activeBlock);
    case LBlock:
        return canLGoDown(activeBlock);
    case JBlock:
        return canJGoDown(activeBlock);
    case ZBlock:
        return canZGoDown(activeBlock);
    case SBlock:
        return canSGoDown(activeBlock);
    }
}

bool canBarGoDown(ActiveBlock activeBlock)
{
    int barCells = 4;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if ((activeBlock.y + barCells >= ROWS))
            return false;
        if (cellInfo[activeBlock.y + barCells][activeBlock.x] != 0)
            return false;
    }
    else
    {
        if ((activeBlock.y + 1 >= ROWS))
            return false;
        for (int x = 0; x < barCells; x++)
        {
            if ((cellInfo[activeBlock.y + 1][activeBlock.x + x] != 0))
                return false;
        }
    };

    return true;
};

bool canBoxGoDown(ActiveBlock activeBlock)
{
    if (activeBlock.y + 2 >= ROWS)
        return false;
    for (int x = 0; x < 2; x++)
    {
        if (cellInfo[activeBlock.y + 2][activeBlock.x + x] != 0)
            return false;
    }
    return true;
}

bool canTGoDown(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x] != 0)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] != 0)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] != 0)
            return false;
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 3][activeBlock.x] != 0)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] != 0)
            return false;
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 2][activeBlock.x + x] != 0)
                return false;
        }
    }
    else
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x] != 0)
            return false;
        if (cellInfo[activeBlock.y + 3][activeBlock.x + 1] != 0)
            return false;
    }
    return true;
}

bool canLGoDown(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        for (int x = 0; x < 2; x++)
        {
            if (cellInfo[activeBlock.y + 3][activeBlock.x + x] != 0)
                return false;
        }
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x] != 0)
            return false;
        for (int x = 1; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] != 0)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x] != 0)
            return false;
        if (cellInfo[activeBlock.y + 3][activeBlock.x + 1] != 0)
            return false;
    }
    else
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 2][activeBlock.x + x] != 0)
                return false;
        }
    }
    return true;
}

bool canJGoDown(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        for (int x = 0; x < 2; x++)
        {
            if (cellInfo[activeBlock.y + 3][activeBlock.x + x] != 0)
                return false;
        }
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 2][activeBlock.x + x] != 0)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] != 0)
            return false;
        if (cellInfo[activeBlock.y + 3][activeBlock.x] != 0)
            return false;
    }
    else
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        for (int x = 0; x < 2; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] != 0)
                return false;
        }
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 2] != 0)
            return false;
    }
    return true;
}

bool canZGoDown(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        for (int x = 1; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 2][activeBlock.x + x] != 0)
                return false;
        }
        if (cellInfo[activeBlock.y + 1][activeBlock.x] != 0)
            return false;
    }
    else
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 3][activeBlock.x] != 0)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] != 0)
            return false;
    }
    return true;
}

bool canSGoDown(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        for (int x = 0; x < 2; x++)
        {
            if (cellInfo[activeBlock.y + 2][activeBlock.x + x] != 0)
                return false;
        }
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] != 0)
            return false;
    }
    else
    {
        if (activeBlock.y + 3 >= ROWS)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x] != 0)
            return false;
        if (cellInfo[activeBlock.y + 3][activeBlock.x + 1] != 0)
            return false;
    }
    return true;
}

// Lock blocks
void lockActiveBlock(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        lockBarBlock(activeBlock);
        break;
    case BoxBlock:
        lockBoxBlock(activeBlock);
        break;
    case TBlock:
        lockTBlock(activeBlock);
        break;
    case LBlock:
        lockLBlock(activeBlock);
        break;
    case JBlock:
        lockJBlock(activeBlock);
        break;
    case ZBlock:
        lockZBlock(activeBlock);
        break;
    case SBlock:
        lockSBlock(activeBlock);
        break;
    }
};

void lockBarBlock(ActiveBlock activeBlock)
{
    int barCells = 4;

    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int y = 0; y < barCells; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
    }
    else
    {
        for (int x = 0; x < barCells; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
    };
}

void lockBoxBlock(ActiveBlock activeBlock)
{
    for (int y = 0; y < 2; y++)
    {
        for (int x = 0; x < 2; x++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + x] = 1;
        }
    }
}

void lockTBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        for (int x = 0; x < 3; x++)
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
    }
    else if (activeBlock.orientation == Right)
    {
        for (int y = 0; y < 3; y++)
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
    }
    else if (activeBlock.orientation == Down)
    {
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        for (int x = 0; x < 3; x++)
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
    }
    else
    {
        for (int y = 0; y < 3; y++)
            cellInfo[activeBlock.y + y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
    }
}

void lockLBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < 3; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
        cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
    }
    else if (activeBlock.orientation == Right)
    {
        for (int x = 0; x < 3; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
        cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
    }
    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < 3; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + 1] = 1;
        }
        cellInfo[activeBlock.y][activeBlock.x] = 1;
    }
    else
    {
        cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
        for (int x = 0; x < 3; x++)
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
    }
}

void lockJBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < 3; y++)
            cellInfo[activeBlock.y + y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
    }
    else if (activeBlock.orientation == Right)
    {
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        for (int x = 0; x < 3; x++)
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
    }
    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < 3; y++)
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
    }
    else
    {
        for (int x = 0; x < 3; x++)
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 2] = 1;
    }
}

void lockZBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < 2; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
        for (int x = 1; x < 3; x++)
        {
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
        }
    }
    else
    {
        for (int y = 0; y < 2; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + 1] = 1;
        }
        for (int y = 1; y < 3; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
    }
}

void lockSBlock(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        for (int x = 0; x < 2; x++)
        {
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
        }
        for (int x = 1; x < 3; x++)
        {
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
    }
    else
    {
        for (int y = 0; y < 2; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
        for (int y = 1; y < 3; y++)
        {
            cellInfo[activeBlock.y + y][activeBlock.x + 1] = 1;
        }
    }
}

void drawLockedCells()
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (cellInfo[row][col] == 1)
            {
                DrawRectangle(col * CELL_WIDTH, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, LOCKED_CELL_COLOR);
            }
        }
    }
}

// CAN GO LEFT

bool canBlockGoLeft(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarGoLeft(activeBlock);
    case BoxBlock:
        return canBoxGoLeft(activeBlock);
    case TBlock:
        return canTGoLeft(activeBlock);
    case LBlock:
        return canLGoLeft(activeBlock);
    case JBlock:
        return canJGoLeft(activeBlock);
    case ZBlock:
        return canZGoLeft(activeBlock);
    case SBlock:
        return canSGoLeft(activeBlock);
    }
};

bool canBarGoLeft(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if ((activeBlock.x - 1) < 0)
            return false;
        for (int y = 0; y < barCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else
    {
        if ((activeBlock.x - 1) < 0)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
    };

    return true;
};

bool canBoxGoLeft(ActiveBlock activeBlock)
{
    if (activeBlock.x - 1 < 0)
        return false;
    if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
        return false;
    if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1)
        return false;
    return true;
}

bool canTGoLeft(ActiveBlock activeBlock)
{
    if (activeBlock.x - 1 < 0)
        return false;
    if (activeBlock.orientation == Up)
    {
        if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
            return false;
    }
    else if (activeBlock.orientation == Right)
    {
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1)
            return false;
    }
    else
    {
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1)
            return false;
    }
    return true;
}

bool canLGoLeft(ActiveBlock activeBlock)
{
    if (activeBlock.x - 1 < 0)
        return false;
    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Right)
    {
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                return false;
        }
    }
    else
    {
        if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1)
            return false;
    }
    return true;
}

bool canJGoLeft(ActiveBlock activeBlock)
{
    if (activeBlock.x - 1 < 0)
        return false;
    if (activeBlock.orientation == Up)
    {
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 2][activeBlock.x - 1] == 1)
            return false;
    }
    else if (activeBlock.orientation == Right)
    {
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    else
    {
        if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
            return false;
    }
    return true;
}

bool canZGoLeft(ActiveBlock activeBlock)
{
    if (activeBlock.x - 1 < 0)
        return false;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (cellInfo[activeBlock.y][activeBlock.x - 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
            return false;
    }
    else
    {
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        for (int y = 1; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
    }
    return true;
}

bool canSGoLeft(ActiveBlock activeBlock)
{
    if (activeBlock.x - 1 < 0)
        return false;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1)
            return false;
    }
    else
    {
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1)
            return false;
    }
    return true;
}

// CAN GO RIGHT

bool canBlockGoRight(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarGoRight(activeBlock);
    case BoxBlock:
        return canBoxGoRight(activeBlock);
    case TBlock:
        return canTGoRight(activeBlock);
    case LBlock:
        return canLGoRight(activeBlock);
    case JBlock:
        return canJGoRight(activeBlock);
    case ZBlock:
        return canZGoRight(activeBlock);
    case SBlock:
        return canSGoRight(activeBlock);
    }
};

bool canBarGoRight(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x + 1 >= COLS)
            return false;
        for (int y = 0; y < barCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] != 0)
                return false;
        }
    }
    else
    {
        if (activeBlock.x + barCells >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + barCells] != 0)
            return false;
    };
    return true;
};

bool canBoxGoRight(ActiveBlock activeBlock)
{
    if (activeBlock.x + 2 >= COLS)
        return false;
    for (int y = 0; y < 2; y++)
    {
        if (cellInfo[activeBlock.y + y][activeBlock.x + 2] == 1)
            return false;
    }
    return true;
}

bool canTGoRight(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 3] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1)
            return false;
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1)
            return false;
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1)
            return false;
    }
    else
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 2] == 1)
                return false;
        }
    }
    return true;
}

bool canLGoRight(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1)
            return false;
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 3] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
            return false;
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 2] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 3] == 1)
                return false;
        }
    }
    return true;
}

bool canJGoRight(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 2] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1)
            return false;
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 2] == 1)
            return false;
        for (int y = 1; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 3] == 1)
                return false;
        }
    }
    return true;
}

bool canZGoRight(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 2] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1)
            return false;
    }
    else
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 2] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1)
            return false;
    }
    return true;
}

bool canSGoRight(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.x + 3 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 3] == 1)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1)
            return false;
    }
    else
    {
        if (activeBlock.x + 2 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
            return false;
        for (int y = 1; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 2] == 1)
                return false;
        }
    }
    return true;
}

// CAN ROTATE

bool canBlockRotate(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        return canBarRotate(activeBlock);
    case BoxBlock:
        return canBoxRotate(activeBlock);
    case TBlock:
        return canTRotate(activeBlock);
    case LBlock:
        return canLRotate(activeBlock);
    case JBlock:
        return canJRotate(activeBlock);
    case ZBlock:
        return canZRotate(activeBlock);
    case SBlock:
        return canSRotate(activeBlock);
    }
};

bool canBarRotate(ActiveBlock activeBlock)
{
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if ((activeBlock.x - 1) < 0)
            return false;
        if ((activeBlock.x - 1) + barCells >= COLS)
            return false;
        for (int x = -1; x < barCells - 1; x++)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                return false;
        }
    }
    else
    {
        if ((activeBlock.y) + barCells >= ROWS)
            return false;
        for (int y = 0; y < barCells; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    };

    return true;
};

bool canBoxRotate(ActiveBlock activeBlock)
{
    // same roatainon
    return true;
}

bool canTRotate(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
            return false;
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
            return false;
    }
    return true;
}

bool canLRotate(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
            return false;
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 2] == 1)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1)
            return false;
    }
    return true;
}

bool canJRotate(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up)
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x] == 1)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Right)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                return false;
        }
    }
    else if (activeBlock.orientation == Down)
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int x = 0; x < 3; x++)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                return false;
        }
        if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1)
            return false;
    }
    else
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1)
            return false;
        for (int y = 0; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    }
    return true;
}

bool canZRotate(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        for (int y = 1; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                return false;
        }
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int x = 0; x < 2; x++)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                return false;
        }
        for (int x = 1; x < 3; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                return false;
        }
    }
    return true;
}

bool canSRotate(ActiveBlock activeBlock)
{
    if (activeBlock.orientation == Up || activeBlock.orientation == Down)
    {
        if (activeBlock.y + 2 >= ROWS)
            return false;
        if (activeBlock.x + 1 >= COLS)
            return false;
        for (int y = 1; y < 3; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                return false;
        }
        for (int y = 0; y < 2; y++)
        {
            if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                return false;
        }
    }
    else
    {
        if (activeBlock.y + 1 >= ROWS)
            return false;
        if (activeBlock.x + 2 >= COLS)
            return false;
        for (int x = 0; x < 2; x++)
        {
            if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                return false;
        }
        for (int x = 1; x < 3; x++)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                return false;
        }
    }
    return true;
}

// ROTATE
void rotateBlock(ActiveBlock &activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        switch (activeBlock.orientation)
        {
        case Up:
        case Down:
            activeBlock.x++;
            activeBlock.orientation = Right;
            break;
        case Right:
        case Left:
            activeBlock.x++;
            activeBlock.y--;
            activeBlock.orientation = Up;
            break;
        }
        break;
    case BoxBlock:
        break;
    case TBlock:
    case LBlock:
    case JBlock:
    case ZBlock:
    case SBlock:
        switch (activeBlock.orientation)
        {
        case Up:
            activeBlock.orientation = Right;
            break;
        case Right:
            activeBlock.orientation = Down;
            break;
        case Down:
            activeBlock.orientation = Left;
            break;
        case Left:
            activeBlock.orientation = Up;
            break;
        }
        break;
    }
}

// cleating fulfilled lines
void clearLines()
{
    int linesCleard = 0;

    for (int r = ROWS - 1; r >= 0; r--)
    {
        bool fullLine = true;
        for (int c = 0; c < COLS; c++)
        {
            if (cellInfo[r][c] == 0)
            {
                fullLine = false;
                break;
            }
        }

        if (fullLine)
        {
            linesCleard += 1;
            for (int y = r; y > 0; y--)
            {
                for (int x = 0; x < COLS; x++)
                {
                    cellInfo[y][x] = cellInfo[y - 1][x]; // the above row will be copid to the down ward part
                }
            }

            r++;
        }
    }

    if (linesCleard == 1)
        score += 100;
    else if (linesCleard == 2)
        score += 200;
    else if (linesCleard == 3)
        score += 300;

    totalLines += linesCleard;
}

// gamover series check for bloska
bool gameOver(ActiveBlock activeBlock)
{
    switch (activeBlock.block)
    {
    case BarBlock:
        if (activeBlock.orientation == Up || activeBlock.orientation == Down)
        {
            for (int y = 0; y < 4; y++)
            {
                if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                    return true;
            }
        }
        else
        {
            for (int x = 0; x < 4; x++)
            {
                if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                    return true;
            }
        }
        break;
    case BoxBlock:
        for (int y = 0; y < 2; y++)
        {
            for (int x = 0; x < 2; x++)
            {
                if (cellInfo[activeBlock.y + y][activeBlock.x + x] == 1)
                    return true;
            }
        }
        break;
    case TBlock:
        if (activeBlock.orientation == Up)
        {
            for (int x = 0; x < 3; x++)
            {
                if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                    return true;
            }
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
                return true;
        }
        else if (activeBlock.orientation == Right)
        {
            for (int y = 0; y < 3; y++)
            {
                if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                    return true;
            }
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
                return true;
        }
        else if (activeBlock.orientation == Down)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
                return true;
            for (int x = 0; x < 3; x++)
            {
                if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                    return true;
            }
        }
        else
        {
            for (int y = 0; y < 3; y++)
            {
                if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                    return true;
            }
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
                return true;
        }
        break;
    case LBlock:
        if (activeBlock.orientation == Up)
        {
            for (int y = 0; y < 3; y++)
            {
                if (cellInfo[activeBlock.y + y][activeBlock.x] == 1)
                    return true;
            }
            if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1)
                return true;
        }
        else if (activeBlock.orientation == Right)
        {
            for (int x = 0; x < 3; x++)
            {
                if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                    return true;
            }
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
                return true;
        }
        else if (activeBlock.orientation == Down)
        {
            if (cellInfo[activeBlock.y][activeBlock.x] == 1)
                return true;
            for (int y = 0; y < 3; y++)
            {
                if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                    return true;
            }
        }
        else
        {
            if (cellInfo[activeBlock.y][activeBlock.x + 2] == 1)
                return true;
            for (int x = 0; x < 3; x++)
            {
                if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                    return true;
            }
        }
        break;
    case JBlock:
        if (activeBlock.orientation == Up)
        {
            for (int y = 0; y < 3; y++)
            {
                if (cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1)
                    return true;
            }
            if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1)
                return true;
        }
        else if (activeBlock.orientation == Right)
        {
            if (cellInfo[activeBlock.y][activeBlock.x] == 1)
                return true;
            for (int x = 0; x < 3; x++)
            {
                if (cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1)
                    return true;
            }
        }
        else if (activeBlock.orientation == Down)
        {
            if (cellInfo[activeBlock.y][activeBlock.x] == 1)
                return true;
            if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
                return true;
            if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1)
                return true;
        }
        else
        {
            for (int x = 0; x < 3; x++)
            {
                if (cellInfo[activeBlock.y][activeBlock.x + x] == 1)
                    return true;
            }
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1)
                return true;
        }
        break;
    case ZBlock:
        if (activeBlock.orientation == Up || activeBlock.orientation == Down)
        {
            if (cellInfo[activeBlock.y][activeBlock.x] == 1)
                return true;
            if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1)
                return true;
        }
        else
        {
            if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
                return true;
            if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1)
                return true;
        }
        break;
    case SBlock:
        if (activeBlock.orientation == Up || activeBlock.orientation == Down)
        {
            if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1)
                return true;
            if (cellInfo[activeBlock.y][activeBlock.x + 2] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
                return true;
        }
        else
        {
            if (cellInfo[activeBlock.y][activeBlock.x] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1)
                return true;
            if (cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1)
                return true;
            if (cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1)
                return true;
        }
        break;
    }
    return false;
}

void drawInfoArea()
{
    int WIDTH = BOARD_WIDTH + 25;
    DrawLine(BOARD_WIDTH, 0, BOARD_WIDTH, BOARD_HEIGHT, BLACK);
    DrawText("TETRIS", WIDTH + 30, 20, 35, BLACK);
    DrawText("Lines cleard: ", WIDTH + 10, 80, 20, BLACK);
    DrawText(TextFormat("%d", totalLines), WIDTH + 10, 100, 20, BLACK);
    DrawText("Score:", WIDTH + 10, 160, 20, BLACK);
    DrawText(TextFormat("%d", score), WIDTH + 10, 185, 25, BLACK);
};

void resetGame(ActiveBlock &activeBlock)
{
    initCells();
    score = 0;
    totalLines = 0;
    isGameOver = false;
    fallDelay = 0;
    spawnBlock(activeBlock);
};
