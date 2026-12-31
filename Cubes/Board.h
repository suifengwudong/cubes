#pragma once

#include "Config.h"

constexpr int BOARD_ROWS = 20;
constexpr int BOARD_COLUMNS = 10;

// 棋盘。0 表示空格，其它值表示该格砖块的图形编号加一。
class Board
{
public:
    void Clear();
    int At(int row, int column) const;
    void Set(int row, int column, int value);
    bool IsFilled(int row, int column) const;

    // 消除所有填满的行，返回消除的行数
    int ClearFullRows();

    // 删除整行，其上方的行整体下移，最顶行清空
    void DeleteRow(int row);

    // 删除整列
    void DeleteColumn(int column);

    // 删除矩形区间，边界含端点
    void ClearArea(int firstRow, int firstColumn, int lastRow, int lastColumn);

private:
    int cells[BOARD_ROWS][BOARD_COLUMNS] = {};
};

// 方块集：一次下落的四格组合
struct BrickSet
{
    HBITMAP img = nullptr;
    int cellX = 0;
    int cellY = 0;
    int shape[4][4] = {};
    int shapeId = 0;
    int orientId = 0;
};

// 单个方块，癞子模式的道具使用该结构
struct Brick
{
    HBITMAP img = nullptr;
    int id = 0;
    int cellX = 0;
    int cellY = 0;
};

BrickSet CreateBrickSet(HBITMAP img, int cellX, int cellY, int shapeId, int orientId);
Brick CreateBrick(HBITMAP img, int id, int cellX, int cellY);

// 收拢方块集的横坐标，使所有实心格落在棋盘列范围内
void ClampBrickSet(BrickSet& set);

// 下落一格，被挡住时退回原位并返回 true
bool MoveBrickSetDown(const Board& board, BrickSet& set);
bool MoveBrickDown(const Board& board, Brick& brick);

// 左右移动一格，被挡住时返回 false
bool MoveBrickSetLeft(const Board& board, BrickSet& set);
bool MoveBrickSetRight(const Board& board, BrickSet& set);
bool MoveBrickLeft(const Board& board, Brick& brick);
bool MoveBrickRight(const Board& board, Brick& brick);

// 顺时针旋转一次，旋转后位置非法时退回原朝向并返回 false
bool RotateBrickSet(const Board& board, BrickSet& set);

// 返回 [0, bound) 内的随机整数
int RandomInt(int bound);
