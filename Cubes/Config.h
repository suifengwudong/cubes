#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN // 从 Windows 头文件中排除极少使用的内容
#define NOMINMAX            // windows.h 的 min / max 宏会与标准库同名函数冲突
#include <windows.h>

#include <chrono>
#include <filesystem>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "resource.h"

// 运行时读取的资源与存档都以可执行文件所在目录为基准，
// 这样无论从哪里启动程序，都不依赖启动时的工作目录
inline std::filesystem::path ExecutableDirectory()
{
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    return std::filesystem::path(path).parent_path();
}

// 窗体尺寸
constexpr int WINDOW_TITLEBARHEIGHT = 32;
constexpr int WINDOW_WIDTH = 708;
constexpr int WINDOW_HEIGHT = 810;
constexpr int GAME_WIDTH = 360;
constexpr int GAME_HEIGHT = 780;

// 单格尺寸
constexpr int CELL_WIDTH = 30;
constexpr int CELL_HEIGHT = 30;

// 背景网格
constexpr int BG_COLUMNS = WINDOW_WIDTH / CELL_WIDTH;
constexpr int BG_ROWS = WINDOW_HEIGHT / CELL_HEIGHT - 1;

// 游戏区网格：左右各有一列石头，中间 10 列用于落方块
constexpr int BRICK_COLUMNS = GAME_WIDTH / CELL_WIDTH;

// 方块集在游戏区中的落点：单元坐标 x 落在屏幕第 x 列，单元坐标 y 落在屏幕第 y + 4 行
constexpr int PIECE_SCREEN_ROW_OFFSET = 4;

// 棋盘在游戏区中的位置：棋盘第 0 行位于屏幕第 5 行，第 0 列位于屏幕第 1 列
constexpr int BOARD_SCREEN_ROW = 5;
constexpr int BOARD_SCREEN_COLUMN = 1;

// 预览方块停留的单元坐标
constexpr int PREVIEW_CELL_X = BRICK_COLUMNS + 4;
constexpr int PREVIEW_CELL_Y = 20;

// 定时器：整个游戏由一个定时器驱动
constexpr UINT_PTR TIMER_GAMETICK = 1;
constexpr UINT TIMER_GAMETICK_ELAPSE = 16;

// 场景
enum class StageId
{
    Start,
    Game,
    GameFool,
    Over,
    Pause,
    Help,
    Settings,
    Savings,
};

// 音量
constexpr int VOLUME_INIT = 200;
constexpr int VOLUME_VAR = 50;
constexpr int VOLUME_MAX = 1000;

// 单行消除得分与多行消除倍率
constexpr int SINGLE_POINT_INIT = 100;
constexpr int SINGLE_POINT_STEP = 50;
constexpr int SINGLE_POINT_MIN = 50;
constexpr int SINGLE_POINT_MAX = 1000;
constexpr int MAGNIFY_INIT = 2;
constexpr int MAGNIFY_MIN = 1;
constexpr int MAGNIFY_MAX = 8;

// 下落速度：数值越大间隔越长，每单位对应 50 毫秒
constexpr int SPEED_INIT = 20;
constexpr int SPEED_MIN = 5;
constexpr int SPEED_MAX = 35;
constexpr int SPEED_MS_PER_UNIT = 50;

// 方块落定得分
constexpr int LOCK_SCORE = 10;

// 道具价格
constexpr int GADGET_ROW_COST = 200;
constexpr int GADGET_COLUMN_COST = 300;
constexpr int GADGET_AREA_COST = 500;

// 自动存档位数量
constexpr int SAVE_SLOT_COUNT = 3;
