#pragma once

#include "Board.h"
#include "Config.h"
#include "Ui.h"

// 键盘与鼠标的按下状态，游戏每个节拍读取一次后清除边沿
struct InputState
{
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
    bool space = false;
    bool escape = false;
    bool gadgetRow = false;
    bool gadgetColumn = false;
    bool gadgetArea = false;
};

struct GameState
{
    HWND hWnd = nullptr;
    StageId stage = StageId::Start;
    Bitmaps bitmaps;

    Board board;
    std::unique_ptr<BrickSet> brickSet;
    std::unique_ptr<BrickSet> previewSet;
    std::unique_ptr<Brick> gadget;
    std::vector<std::unique_ptr<Button>> buttons;
    std::vector<std::unique_ptr<Tick>> ticks;

    int score = 0;
    int singlePoint = SINGLE_POINT_INIT;
    int magnifyPoint = MAGNIFY_INIT;
    int bgmVolume = VOLUME_INIT;
    int effectVolume = VOLUME_INIT;
    int speed = SPEED_INIT;
    bool blindMode = false;
    bool foolMode = false;

    // 当前方块已经落定，等待写入棋盘
    bool locked = false;
    // 存在一局尚未结束的游戏，决定退出时要不要写入存档
    bool runActive = false;
    bool clockRunning = false;

    std::chrono::steady_clock::time_point clockStart;
    std::chrono::steady_clock::time_point lastGravity;

    // 计时基准之外已经累计的秒数
    double timeUsed = 0.0;

    int activeSlot = 0;
    unsigned boardRevision = 0;

    InputState input;
};

// 本局用时，单位秒
double GameElapsedSeconds(const GameState& game);

void GameInit(GameState& game, HWND hWnd);
void GameShutdown(GameState& game);

void GameOnKeyDown(GameState& game, WPARAM key);
void GameOnLButtonDown(GameState& game, LPARAM position);
void GameOnRButtonDown(GameState& game, LPARAM position);
void GameOnTimer(GameState& game);
