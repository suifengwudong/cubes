#include "Board.h"

namespace
{
// 七种方块、四种朝向的形状表。每种朝向按行优先排成 16 个格子。
const int SHAPES[7][4][16] =
{
    {
        {1,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0},
        {0,1,0,0,1,1,0,0,1,0,0,0,0,0,0,0},
        {1,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0},
        {0,1,0,0,1,1,0,0,1,0,0,0,0,0,0,0}},
    {
        {0,1,1,0,1,1,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,0,1,1,0,0,0,1,0,0,0,0,0,0},
        {0,1,1,0,1,1,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,0,1,1,0,0,0,1,0,0,0,0,0,0}},
    {
        {1,1,0,0,0,1,0,0,0,1,0,0,0,0,0,0},
        {1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,0,1,0,0,0,1,1,0,0,0,0,0,0},
        {0,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0}},
    {
        {1,1,0,0,1,0,0,0,1,0,0,0,0,0,0,0},
        {1,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0},
        {0,1,0,0,0,1,0,0,1,1,0,0,0,0,0,0},
        {1,1,1,0,0,0,1,0,0,0,0,0,0,0,0,0}},
    {
        {0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0},
        {0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0},
        {0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0},
        {0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0}},
    {
        {1,1,0,0,1,1,0,0,0,0,0,0,0,0,0,0},
        {1,1,0,0,1,1,0,0,0,0,0,0,0,0,0,0},
        {1,1,0,0,1,1,0,0,0,0,0,0,0,0,0,0},
        {1,1,0,0,1,1,0,0,0,0,0,0,0,0,0,0}},
    {
        {0,0,0,0,1,1,1,0,0,1,0,0,0,0,0,0},
        {1,0,0,0,1,1,0,0,1,0,0,0,0,0,0,0},
        {0,1,0,0,1,1,1,0,0,0,0,0,0,0,0,0},
        {0,1,0,0,1,1,0,0,0,1,0,0,0,0,0,0}}
};

int ShapeOffset(int row, int column)
{
    return 4 * row + column;
}

// 按 shapeId 与 orientId 重新填充方块集的形状
void ApplyShape(BrickSet& set)
{
    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 4; ++column)
            set.shape[row][column] = SHAPES[set.shapeId][set.orientId][ShapeOffset(row, column)];
}

// 方块集的实心格是否触及棋盘下边界或已落定的砖块
bool BrickSetBlocked(const Board& board, const BrickSet& set)
{
    for (int row = 0; row < 4; ++row)
    {
        for (int column = 0; column < 4; ++column)
        {
            if (!set.shape[row][column])
                continue;

            const int boardRow = set.cellY + row - 1;
            const int boardColumn = set.cellX + column - 1;

            // 左右墙与下边界始终有效，顶部出生区只跳过棋盘砖块的判定
            if (boardColumn < 0 || boardColumn >= BOARD_COLUMNS)
                return true;
            if (boardRow >= BOARD_ROWS)
                return true;
            if (boardRow < 0)
                continue;
            if (board.IsFilled(boardRow, boardColumn))
                return true;
        }
    }
    return false;
}

// 单个方块是否触及棋盘下边界、左右墙体或已落定的砖块
bool BrickBlocked(const Board& board, const Brick& brick)
{
    const int boardRow = brick.cellY - 1;
    const int boardColumn = brick.cellX - 1;

    if (boardColumn < 0 || boardColumn >= BOARD_COLUMNS)
        return true;
    if (boardRow >= BOARD_ROWS)
        return true;
    if (boardRow < 0)
        return false;
    return board.IsFilled(boardRow, boardColumn);
}
}

void Board::Clear()
{
    for (int row = 0; row < BOARD_ROWS; ++row)
        for (int column = 0; column < BOARD_COLUMNS; ++column)
            cells[row][column] = 0;
}

int Board::At(int row, int column) const
{
    if (row < 0 || row >= BOARD_ROWS || column < 0 || column >= BOARD_COLUMNS)
        return 0;
    return cells[row][column];
}

void Board::Set(int row, int column, int value)
{
    if (row < 0 || row >= BOARD_ROWS || column < 0 || column >= BOARD_COLUMNS)
        return;
    cells[row][column] = value;
}

bool Board::IsFilled(int row, int column) const
{
    return At(row, column) != 0;
}

void Board::DeleteRow(int row)
{
    if (row < 0 || row >= BOARD_ROWS)
        return;

    for (int current = row; current > 0; --current)
        for (int column = 0; column < BOARD_COLUMNS; ++column)
            cells[current][column] = cells[current - 1][column];

    for (int column = 0; column < BOARD_COLUMNS; ++column)
        cells[0][column] = 0;
}

void Board::DeleteColumn(int column)
{
    if (column < 0 || column >= BOARD_COLUMNS)
        return;

    for (int row = 0; row < BOARD_ROWS; ++row)
        cells[row][column] = 0;
}

void Board::ClearArea(int firstRow, int firstColumn, int lastRow, int lastColumn)
{
    for (int row = firstRow; row <= lastRow; ++row)
        for (int column = firstColumn; column <= lastColumn; ++column)
            Set(row, column, 0);
}

int Board::ClearFullRows()
{
    int cleared = 0;
    for (int row = BOARD_ROWS - 1; row >= 0; --row)
    {
        bool full = true;
        for (int column = 0; column < BOARD_COLUMNS; ++column)
        {
            if (cells[row][column] == 0)
            {
                full = false;
                break;
            }
        }

        if (full)
        {
            DeleteRow(row);
            ++cleared;
            ++row; // 上方的行落下来后要重新检查同一行
        }
    }
    return cleared;
}

BrickSet CreateBrickSet(HBITMAP img, int cellX, int cellY, int shapeId, int orientId)
{
    BrickSet set;
    set.img = img;
    set.cellX = cellX;
    set.cellY = cellY;
    set.shapeId = shapeId;
    set.orientId = orientId;
    ApplyShape(set);
    return set;
}

Brick CreateBrick(HBITMAP img, int id, int cellX, int cellY)
{
    Brick brick;
    brick.img = img;
    brick.id = id;
    brick.cellX = cellX;
    brick.cellY = cellY;
    return brick;
}

void ClampBrickSet(BrickSet& set)
{
    int firstOccupied = 4;
    int lastOccupied = -1;
    for (int row = 0; row < 4; ++row)
    {
        for (int column = 0; column < 4; ++column)
        {
            if (!set.shape[row][column])
                continue;
            if (column < firstOccupied)
                firstOccupied = column;
            if (column > lastOccupied)
                lastOccupied = column;
        }
    }

    if (lastOccupied < 0)
        return;

    // 单元坐标 x 落在屏幕第 x 列，合法范围为 [1, BOARD_COLUMNS]
    if (set.cellX + firstOccupied < 1)
        set.cellX = 1 - firstOccupied;
    if (set.cellX + lastOccupied > BOARD_COLUMNS)
        set.cellX = BOARD_COLUMNS - lastOccupied;
}

bool MoveBrickSetDown(const Board& board, BrickSet& set)
{
    ++set.cellY;
    if (BrickSetBlocked(board, set))
    {
        --set.cellY;
        return true;
    }
    return false;
}

bool MoveBrickDown(const Board& board, Brick& brick)
{
    ++brick.cellY;
    if (BrickBlocked(board, brick))
    {
        --brick.cellY;
        return true;
    }
    return false;
}

bool MoveBrickSetLeft(const Board& board, BrickSet& set)
{
    --set.cellX;
    if (BrickSetBlocked(board, set))
    {
        ++set.cellX;
        return false;
    }
    return true;
}

bool MoveBrickSetRight(const Board& board, BrickSet& set)
{
    ++set.cellX;
    if (BrickSetBlocked(board, set))
    {
        --set.cellX;
        return false;
    }
    return true;
}

bool MoveBrickLeft(const Board& board, Brick& brick)
{
    --brick.cellX;
    if (BrickBlocked(board, brick))
    {
        ++brick.cellX;
        return false;
    }
    return true;
}

bool MoveBrickRight(const Board& board, Brick& brick)
{
    ++brick.cellX;
    if (BrickBlocked(board, brick))
    {
        --brick.cellX;
        return false;
    }
    return true;
}

bool RotateBrickSet(const Board& board, BrickSet& set)
{
    const int previousOrient = set.orientId;
    set.orientId = (set.orientId + 1) % 4;
    ApplyShape(set);

    if (BrickSetBlocked(board, set))
    {
        set.orientId = previousOrient;
        ApplyShape(set);
        return false;
    }
    return true;
}

int RandomInt(int bound)
{
    static std::mt19937 engine{ std::random_device{}() };
    std::uniform_int_distribution<int> distribution(0, bound - 1);
    return distribution(engine);
}
