#pragma once

#include "Config.h"

// 开始游戏按钮
constexpr int BUTTON_STARTGAME_WIDTH = 460;
constexpr int BUTTON_STARTGAME_HEIGHT = 200;
constexpr int BUTTON_STARTGAME_X = (WINDOW_WIDTH - BUTTON_STARTGAME_WIDTH) / 2;
constexpr int BUTTON_STARTGAME_Y = (WINDOW_HEIGHT - BUTTON_STARTGAME_HEIGHT) / 2;

// 图标按钮（帮助、设置、存档、返回）
constexpr int BUTTON_ICON_SIZE = 70;
constexpr int BUTTON_HELP_X = WINDOW_WIDTH - BUTTON_ICON_SIZE - 30;
constexpr int BUTTON_HELP_Y = WINDOW_HEIGHT - BUTTON_ICON_SIZE - 35;
constexpr int BUTTON_RETURN_X = WINDOW_WIDTH - BUTTON_ICON_SIZE - 30;
constexpr int BUTTON_RETURN_Y = 35;

// 得分牌
constexpr int BUTTON_SCORE_X = 360;
constexpr int BUTTON_SCORE_Y = 30;
constexpr int BUTTON_SCORE_WIDTH = 300;
constexpr int BUTTON_SCORE_HEIGHT = 180;

// 方向键
constexpr int DIRECTION_BUTTON_WIDTH = 70;
constexpr int DIRECTION_BUTTON_HEIGHT = 50;
constexpr int DIRECTION_BUTTON_X = 480;
constexpr int DIRECTION_BUTTON_Y = 420;

// 加减号按钮
constexpr int STEADY_BUTTON_WIDTH = 70;
constexpr int STEADY_BUTTON_HEIGHT = 70;
constexpr int STEADY_BUTTON_X = 330;
constexpr int STEADY_BUTTON_Y = 30;

// 存档位
constexpr int SAVINGS_WIDTH = 230;
constexpr int SAVINGS_HEIGHT = 100;
constexpr int SAVINGS_X = (WINDOW_WIDTH - SAVINGS_WIDTH) / 2;
constexpr int SAVINGS_Y = (WINDOW_HEIGHT - SAVINGS_HEIGHT) / 2;

// 打勾
constexpr int TICK_WIDTH = 50;
constexpr int TICK_HEIGHT = 50;
constexpr int TICK_SOURCE_WIDTH = 140;
constexpr int TICK_SOURCE_HEIGHT = 70;
constexpr int TICK_X = 270;
constexpr int TICK_Y = 665;

enum class ButtonId
{
    StartGame = 1001,
    EndGame = 1002,
    RestartGame = 1003,
    ContinueGame = 1004,
    Settings = 1006,
    Help = 1007,
    Save = 1008,
    Return = 1009,
    BgmPlus = 1011,
    BgmMinus = 1012,
    EffectPlus = 1013,
    EffectMinus = 1014,
    SinglePointPlus = 1015,
    SinglePointMinus = 1016,
    MagnifyPlus = 1017,
    MagnifyMinus = 1018,
    SpeedPlus = 1019,
    SpeedMinus = 1020,
    Savings1 = 1023,
    Savings2 = 1024,
    Savings3 = 1025,
    Down = 1030,
    Left = 1031,
    Right = 1032,
    Up = 1033,
};

enum class TickId
{
    BlindMode = 1035,
    FoolMode = 1036,
};

enum class ButtonDraw
{
    Image,
    Up,
    Down,
    Left,
    Right,
    Plus,
    Minus,
};

struct Button
{
    ButtonId id = ButtonId::StartGame;
    HBITMAP img = nullptr;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    int originWidth = 0;
    int originHeight = 0;
    ButtonDraw draw = ButtonDraw::Image;
};

struct Tick
{
    TickId id = TickId::BlindMode;
    HBITMAP img = nullptr;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    int originWidth = 0;
    int originHeight = 0;
    bool state = false;
};

// 程序运行期间用到的全部位图资源
struct Bitmaps
{
    HBITMAP title = nullptr;
    HBITMAP help = nullptr;
    HBITMAP settings = nullptr;
    HBITMAP save = nullptr;
    HBITMAP returnIcon = nullptr;
    HBITMAP saving = nullptr;
    HBITMAP start = nullptr;
    HBITMAP gameOver = nullptr;
    HBITMAP restart = nullptr;
    HBITMAP continueIcon = nullptr;
    HBITMAP rock = nullptr;
    HBITMAP brick = nullptr;
    HBITMAP gadget = nullptr;
    HBITMAP tick = nullptr;
    HBITMAP whiteBackground = nullptr;
    HBITMAP gameBackground = nullptr;

    void Load(HINSTANCE instance, HWND hWnd);
    void Release();
};

std::unique_ptr<Button> MakeButton(ButtonId id, HBITMAP image, int x, int y, int width, int height,
                                   int originWidth, int originHeight,
                                   ButtonDraw draw = ButtonDraw::Image);

std::unique_ptr<Tick> MakeTick(TickId id, HBITMAP image, int x, int y, int width, int height,
                               int originWidth, int originHeight, bool state);

// 返回鼠标位置处的按钮或打勾，未命中时返回空指针
Button* HitTestButton(std::vector<std::unique_ptr<Button>>& buttons, int x, int y);
Tick* HitTestTick(std::vector<std::unique_ptr<Tick>>& ticks, int x, int y);
