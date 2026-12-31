#pragma once

#include "Config.h"
#include "Game.h"

// 用 GDI 绘制形状按钮（方向键、加减号），不依赖位图
void DrawButtonIcon(HDC hdc, const Button& button);

class Renderer
{
public:
    void Init(HWND hWnd);
    void Shutdown();

    // 处理一次 WM_PAINT
    void Draw(const GameState& game);

private:
    void RefreshBoardCache(const GameState& game);

    HWND hWnd = nullptr;
    HDC backDc = nullptr;
    HBITMAP backBitmap = nullptr;
    HGDIOBJ backBitmapOld = nullptr;
    HDC sourceDc = nullptr;
    HDC boardDc = nullptr;
    HBITMAP boardBitmap = nullptr;
    HGDIOBJ boardBitmapOld = nullptr;
    unsigned cachedRevision = 0;
    bool cachedBlindMode = false;
    bool boardCached = false;
    HFONT fontSmall = nullptr;
    HFONT fontMedium = nullptr;
    HFONT fontLarge = nullptr;
};
