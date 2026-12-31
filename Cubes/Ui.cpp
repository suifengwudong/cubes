#include "Ui.h"

namespace
{
// 生成指定纯色的背景位图
HBITMAP CreateSolidBackground(HWND hWnd, COLORREF color)
{
    HDC windowDc = GetDC(hWnd);
    HDC bufferDc = CreateCompatibleDC(windowDc);

    HBITMAP output = CreateCompatibleBitmap(windowDc, WINDOW_WIDTH, WINDOW_HEIGHT);
    HGDIOBJ previousBitmap = SelectObject(bufferDc, output);

    RECT wholeWindow = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(bufferDc, &wholeWindow, brush);

    DeleteObject(brush);
    SelectObject(bufferDc, previousBitmap);
    DeleteDC(bufferDc);
    ReleaseDC(hWnd, windowDc);

    return output;
}

// 用石头图案围出游戏区与右侧面板的边框，并铺一层白底
HBITMAP CreateGameBackground(HWND hWnd, HBITMAP rock)
{
    HDC windowDc = GetDC(hWnd);
    HDC bufferDc = CreateCompatibleDC(windowDc);
    HDC sourceDc = CreateCompatibleDC(windowDc);

    HBITMAP output = CreateCompatibleBitmap(windowDc, WINDOW_WIDTH, WINDOW_HEIGHT);
    HGDIOBJ previousBuffer = SelectObject(bufferDc, output);

    RECT wholeWindow = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(bufferDc, &wholeWindow, whiteBrush);
    DeleteObject(whiteBrush);

    RECT gameArea = { 0, 0, GAME_WIDTH, GAME_HEIGHT };
    HBRUSH gameBrush = CreateSolidBrush(RGB(10, 10, 10));
    FillRect(bufferDc, &gameArea, gameBrush);
    DeleteObject(gameBrush);

    RECT separator = { 0, 145, GAME_WIDTH, 150 };
    HBRUSH separatorBrush = CreateSolidBrush(RGB(237, 28, 36));
    FillRect(bufferDc, &separator, separatorBrush);
    DeleteObject(separatorBrush);

    SelectObject(sourceDc, rock);
    for (int row = 0; row < BG_ROWS; ++row)
    {
        BitBlt(bufferDc, 0, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, sourceDc, 0, 0, SRCCOPY);
        BitBlt(bufferDc, (BRICK_COLUMNS - 1) * CELL_WIDTH, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, sourceDc, 0, 0, SRCCOPY);
        BitBlt(bufferDc, (BG_COLUMNS - 1) * CELL_WIDTH, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, sourceDc, 0, 0, SRCCOPY);
    }
    for (int column = 0; column < BG_COLUMNS; ++column)
    {
        BitBlt(bufferDc, column * CELL_WIDTH, 0, CELL_WIDTH, CELL_HEIGHT, sourceDc, 0, 0, SRCCOPY);
        BitBlt(bufferDc, column * CELL_WIDTH, (BG_ROWS - 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, sourceDc, 0, 0, SRCCOPY);
    }
    for (int column = 12; column < BG_COLUMNS; ++column)
    {
        BitBlt(bufferDc, column * CELL_WIDTH, 8 * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, sourceDc, 0, 0, SRCCOPY);
        BitBlt(bufferDc, column * CELL_WIDTH, (BG_ROWS - 9) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, sourceDc, 0, 0, SRCCOPY);
    }

    SelectObject(bufferDc, previousBuffer);
    DeleteDC(sourceDc);
    DeleteDC(bufferDc);
    ReleaseDC(hWnd, windowDc);

    return output;
}
}

void Bitmaps::Load(HINSTANCE instance, HWND hWnd)
{
    title = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_TITLE));
    help = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_HELP));
    settings = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_SETTINGS));
    save = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_SAVE));
    returnIcon = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_RETURN));
    saving = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_SAVING));
    start = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_START));
    gameOver = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_GAMEOVER));
    restart = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_RESTART));
    continueIcon = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_CONTINUE));
    rock = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_ROCK));
    brick = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_BRICK));
    gadget = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_GADGET));
    tick = LoadBitmap(instance, MAKEINTRESOURCE(IDB_BITMAP_TICK));

    whiteBackground = CreateSolidBackground(hWnd, RGB(255, 255, 255));
    gameBackground = CreateGameBackground(hWnd, rock);
}

void Bitmaps::Release()
{
    HBITMAP all[] = {
        title, help, settings, save, returnIcon, saving, start, gameOver,
        restart, continueIcon, rock, brick, gadget, tick,
        whiteBackground, gameBackground
    };
    for (HBITMAP bitmap : all)
    {
        if (bitmap != nullptr)
            DeleteObject(bitmap);
    }
    *this = Bitmaps{};
}

std::unique_ptr<Button> MakeButton(ButtonId id, HBITMAP image, int x, int y, int width, int height,
                                   int originWidth, int originHeight, ButtonDraw draw)
{
    auto button = std::make_unique<Button>();
    button->id = id;
    button->img = image;
    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
    button->originWidth = originWidth;
    button->originHeight = originHeight;
    button->draw = draw;
    return button;
}

std::unique_ptr<Tick> MakeTick(TickId id, HBITMAP image, int x, int y, int width, int height,
                               int originWidth, int originHeight, bool state)
{
    auto tick = std::make_unique<Tick>();
    tick->id = id;
    tick->img = image;
    tick->x = x;
    tick->y = y;
    tick->width = width;
    tick->height = height;
    tick->originWidth = originWidth;
    tick->originHeight = originHeight;
    tick->state = state;
    return tick;
}

Button* HitTestButton(std::vector<std::unique_ptr<Button>>& buttons, int x, int y)
{
    for (auto& button : buttons)
    {
        if (button->x <= x && x <= button->x + button->width &&
            button->y <= y && y <= button->y + button->height)
            return button.get();
    }
    return nullptr;
}

Tick* HitTestTick(std::vector<std::unique_ptr<Tick>>& ticks, int x, int y)
{
    for (auto& tick : ticks)
    {
        if (tick->x <= x && x <= tick->x + tick->width &&
            tick->y <= y && y <= tick->y + tick->height)
            return tick.get();
    }
    return nullptr;
}
