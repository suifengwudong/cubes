#include "Renderer.h"

#include <cstdio>

#pragma comment(lib, "Msimg32.lib") // TransparentBlt 所在库

namespace
{
HFONT CreateFontByHeight(int height)
{
    return CreateFont(
        height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, TEXT("仿宋"));
}

void DrawTextWithFont(HDC dc, HFONT font, const wchar_t* text, RECT rect, UINT format)
{
    HGDIOBJ previous = SelectObject(dc, font);
    DrawText(dc, text, -1, &rect, format);
    SelectObject(dc, previous);
}

HBITMAP BackgroundOf(const GameState& game)
{
    if (game.stage == StageId::Game || game.stage == StageId::GameFool)
        return game.bitmaps.gameBackground;
    return game.bitmaps.whiteBackground;
}

// 画一个方块集，screenRowOffset 用于区分游戏区内的方块与右侧预览区的方块
void DrawPiece(HDC targetDc, HDC sourceDc, const BrickSet& set, int screenRowOffset)
{
    SelectObject(sourceDc, set.img);
    for (int row = 0; row < 4; ++row)
    {
        for (int column = 0; column < 4; ++column)
        {
            if (!set.shape[row][column])
                continue;

            TransparentBlt(
                targetDc,
                (set.cellX + column) * CELL_WIDTH,
                (set.cellY + row + screenRowOffset) * CELL_HEIGHT,
                CELL_WIDTH, CELL_HEIGHT,
                sourceDc, CELL_WIDTH * set.shapeId, 0, CELL_WIDTH, CELL_WIDTH,
                RGB(255, 255, 255));
        }
    }
}

void DrawGadget(HDC targetDc, HDC sourceDc, const Brick& brick)
{
    SelectObject(sourceDc, brick.img);
    TransparentBlt(
        targetDc,
        brick.cellX * CELL_WIDTH,
        (brick.cellY + PIECE_SCREEN_ROW_OFFSET) * CELL_HEIGHT,
        CELL_WIDTH, CELL_HEIGHT,
        sourceDc, CELL_WIDTH * brick.id, 0, CELL_WIDTH, CELL_WIDTH,
        RGB(255, 255, 255));
}
}

void DrawButtonIcon(HDC hdc, const Button& button)
{
    const int centerX = button.x + button.width / 2;
    const int centerY = button.y + button.height / 2;
    const int radius = (button.width < button.height ? button.width : button.height) / 2 - 8;
    const COLORREF color = RGB(40, 40, 40);

    HPEN pen = CreatePen(PS_SOLID, 6, color);
    HBRUSH brush = CreateSolidBrush(color);
    HGDIOBJ previousPen = SelectObject(hdc, pen);

    const bool filled = button.draw == ButtonDraw::Up || button.draw == ButtonDraw::Down ||
        button.draw == ButtonDraw::Left || button.draw == ButtonDraw::Right;
    HGDIOBJ previousBrush = SelectObject(hdc, filled ? static_cast<HGDIOBJ>(brush)
                                                     : GetStockObject(NULL_BRUSH));

    switch (button.draw)
    {
    case ButtonDraw::Up:
    {
        POINT points[3] = { { centerX, centerY - radius }, { centerX - radius, centerY + radius }, { centerX + radius, centerY + radius } };
        Polygon(hdc, points, 3);
        break;
    }
    case ButtonDraw::Down:
    {
        POINT points[3] = { { centerX, centerY + radius }, { centerX - radius, centerY - radius }, { centerX + radius, centerY - radius } };
        Polygon(hdc, points, 3);
        break;
    }
    case ButtonDraw::Left:
    {
        POINT points[3] = { { centerX - radius, centerY }, { centerX + radius, centerY - radius }, { centerX + radius, centerY + radius } };
        Polygon(hdc, points, 3);
        break;
    }
    case ButtonDraw::Right:
    {
        POINT points[3] = { { centerX + radius, centerY }, { centerX - radius, centerY - radius }, { centerX - radius, centerY + radius } };
        Polygon(hdc, points, 3);
        break;
    }
    case ButtonDraw::Plus:
        MoveToEx(hdc, centerX - radius, centerY, nullptr);
        LineTo(hdc, centerX + radius, centerY);
        MoveToEx(hdc, centerX, centerY - radius, nullptr);
        LineTo(hdc, centerX, centerY + radius);
        break;
    case ButtonDraw::Minus:
        MoveToEx(hdc, centerX - radius, centerY, nullptr);
        LineTo(hdc, centerX + radius, centerY);
        break;
    default:
        break;
    }

    SelectObject(hdc, previousBrush);
    SelectObject(hdc, previousPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void Renderer::Init(HWND window)
{
    hWnd = window;

    HDC windowDc = GetDC(hWnd);
    backDc = CreateCompatibleDC(windowDc);
    backBitmap = CreateCompatibleBitmap(windowDc, WINDOW_WIDTH, WINDOW_HEIGHT);
    backBitmapOld = SelectObject(backDc, backBitmap);

    sourceDc = CreateCompatibleDC(windowDc);

    boardDc = CreateCompatibleDC(windowDc);
    boardBitmap = CreateCompatibleBitmap(windowDc, GAME_WIDTH, GAME_HEIGHT);
    boardBitmapOld = SelectObject(boardDc, boardBitmap);

    ReleaseDC(hWnd, windowDc);

    fontSmall = CreateFontByHeight(25);
    fontMedium = CreateFontByHeight(35);
    fontLarge = CreateFontByHeight(80);
}

void Renderer::Shutdown()
{
    DeleteObject(fontSmall);
    DeleteObject(fontMedium);
    DeleteObject(fontLarge);
    fontSmall = nullptr;
    fontMedium = nullptr;
    fontLarge = nullptr;

    if (backDc != nullptr)
    {
        SelectObject(backDc, backBitmapOld);
        DeleteDC(backDc);
        backDc = nullptr;
    }
    DeleteObject(backBitmap);
    backBitmap = nullptr;

    if (boardDc != nullptr)
    {
        SelectObject(boardDc, boardBitmapOld);
        DeleteDC(boardDc);
        boardDc = nullptr;
    }
    DeleteObject(boardBitmap);
    boardBitmap = nullptr;

    if (sourceDc != nullptr)
    {
        DeleteDC(sourceDc);
        sourceDc = nullptr;
    }

    hWnd = nullptr;
}

void Renderer::RefreshBoardCache(const GameState& game)
{
    RECT area = { 0, 0, GAME_WIDTH, GAME_HEIGHT };
    HBRUSH background = CreateSolidBrush(RGB(10, 10, 10));
    FillRect(boardDc, &area, background);
    DeleteObject(background);

    if (!game.blindMode)
    {
        SelectObject(sourceDc, game.bitmaps.brick);
        for (int row = 0; row < BOARD_ROWS; ++row)
        {
            for (int column = 0; column < BOARD_COLUMNS; ++column)
            {
                const int value = game.board.At(row, column);
                if (value == 0)
                    continue;

                TransparentBlt(
                    boardDc,
                    (column + BOARD_SCREEN_COLUMN) * CELL_WIDTH,
                    (row + BOARD_SCREEN_ROW) * CELL_HEIGHT,
                    CELL_WIDTH, CELL_HEIGHT,
                    sourceDc, CELL_WIDTH * (value - 1), 0, CELL_WIDTH, CELL_WIDTH,
                    RGB(255, 255, 255));
            }
        }
    }

    cachedRevision = game.boardRevision;
    cachedBlindMode = game.blindMode;
    boardCached = true;
}

void Renderer::Draw(const GameState& game)
{
    PAINTSTRUCT ps;
    HDC windowDc = BeginPaint(hWnd, &ps);

    SelectObject(sourceDc, BackgroundOf(game));
    BitBlt(backDc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, sourceDc, 0, 0, SRCCOPY);

    switch (game.stage)
    {
    case StageId::Start:
    {
        SelectObject(sourceDc, game.bitmaps.title);
        TransparentBlt(backDc, 12, 0, 675, 250, sourceDc, 0, 0, 675, 250, RGB(255, 255, 255));

        RECT hint = { BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y + 250,
                      BUTTON_STARTGAME_X + BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_Y + 300 };
        DrawTextWithFont(backDc, fontSmall, TEXT("使用WASD控制方块移动"), hint, DT_CENTER);
        break;
    }
    case StageId::Game:
    case StageId::GameFool:
    {
        if (!boardCached || cachedRevision != game.boardRevision || cachedBlindMode != game.blindMode)
            RefreshBoardCache(game);

        // 只贴棋盘覆盖的那一块，否则会把背景里的石头边框与红色分隔线一起盖掉
        const int boardLeft = BOARD_SCREEN_COLUMN * CELL_WIDTH;
        const int boardTop = BOARD_SCREEN_ROW * CELL_HEIGHT;
        BitBlt(backDc, boardLeft, boardTop, BOARD_COLUMNS * CELL_WIDTH, BOARD_ROWS * CELL_HEIGHT,
               boardDc, boardLeft, boardTop, SRCCOPY);

        if (game.previewSet != nullptr)
            DrawPiece(backDc, sourceDc, *game.previewSet, 0);
        if (game.gadget != nullptr)
            DrawGadget(backDc, sourceDc, *game.gadget);
        if (game.brickSet != nullptr)
            DrawPiece(backDc, sourceDc, *game.brickSet, PIECE_SCREEN_ROW_OFFSET);

        RECT score = { BUTTON_SCORE_X + 30, BUTTON_SCORE_Y + 50,
                       BUTTON_SCORE_X + BUTTON_SCORE_WIDTH - 30, BUTTON_SCORE_Y + BUTTON_SCORE_HEIGHT };
        wchar_t values[32] = { 0 };
        swprintf(values, 32, L"%.2f\n%d", GameElapsedSeconds(game), game.score);
        DrawTextWithFont(backDc, fontMedium, values, score, DT_RIGHT);
        DrawTextWithFont(backDc, fontMedium, TEXT("用时\n得分"), score, DT_LEFT);

        if (game.stage == StageId::GameFool)
        {
            RECT gadgetHelp = { BUTTON_SCORE_X + 30, BUTTON_SCORE_Y + 260,
                                BUTTON_SCORE_X + BUTTON_SCORE_WIDTH - 20, BUTTON_SCORE_Y + 500 };
            DrawTextWithFont(backDc, fontSmall,
                TEXT("\"J\"键召唤\n删除行方块，200分\n\n\"K\"键召唤\n删除列方块，300分\n\n\"L\"键召唤\n范围删除方块，500分\n\n"),
                gadgetHelp, DT_LEFT);
        }
        break;
    }
    case StageId::Help:
    {
        RECT title = { 30, 20, WINDOW_WIDTH - 30, WINDOW_HEIGHT - 30 };
        DrawTextWithFont(backDc, fontLarge, TEXT("帮助"), title, DT_LEFT);

        RECT body = { 30, 120, WINDOW_WIDTH - 30, WINDOW_HEIGHT - 30 };
        DrawTextWithFont(backDc, fontSmall,
            TEXT("1、按游戏界面的\"开始游戏\"按钮或者F2键来开始游戏,\n\
2、键盘操作：\n\"A\"左移一格；\n\"D\"右移一格；\n\"W\"旋转方块；\n\"S\"方块下移；\n\"Space\"键可以下落到底；\n\"ESC\"键暂停游戏。\n\
3、计分牌显示的内容：\n\
\"得分\"为本局的分数，计分标准为\n\
    下落一个块10分，一次消一行100分、2行200分、\n\
    3行400分、4行800分，幂次递增。\n\
\"用时\"为本局用时"),
            body, DT_LEFT);
        break;
    }
    case StageId::Settings:
    {
        RECT body = { 20, 45, WINDOW_WIDTH - 120, WINDOW_HEIGHT - 30 };

        wchar_t values[25] = { 0 };
        swprintf(values, 25, L"%d\n\n\n%d\n\n\n%d\n\n\n%d\n\n\n%d\n\n\n",
                 game.bgmVolume, game.effectVolume, game.singlePoint, game.magnifyPoint, game.speed);
        DrawTextWithFont(backDc, fontMedium, values, body, DT_RIGHT);

        wchar_t labels[200] = { 0 };
        swprintf(labels, 200, L"设置背景音音量\n\n\n设置音效音量\n\n\n设置单行消除得分\n\n\n设置多行消除倍率\n\n\n设置下落速度\n\n\n游戏模式：\n\n\n    盲打模式      癞子模式\n\n\n");
        DrawTextWithFont(backDc, fontMedium, labels, body, DT_LEFT);
        break;
    }
    default:
        break;
    }

    for (auto& button : game.buttons)
    {
        if (button->draw != ButtonDraw::Image)
        {
            DrawButtonIcon(backDc, *button);
            continue;
        }

        SelectObject(sourceDc, button->img);
        TransparentBlt(backDc, button->x, button->y, button->width, button->height,
                       sourceDc, 0, 0, button->originWidth, button->originHeight, RGB(255, 255, 255));
    }

    for (auto& tick : game.ticks)
    {
        SelectObject(sourceDc, tick->img);
        TransparentBlt(backDc, tick->x, tick->y, tick->width, tick->height,
                       sourceDc, tick->state * (tick->originWidth / 2), 0,
                       tick->originWidth / 2, tick->originHeight, RGB(255, 255, 255));
    }

    BitBlt(windowDc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, backDc, 0, 0, SRCCOPY);

    EndPaint(hWnd, &ps);
}
