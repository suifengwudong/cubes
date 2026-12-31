// Cubes.cpp : 定义应用程序的入口点。

#include "Cubes.h"

#include "Game.h"
#include "Renderer.h"

namespace
{
constexpr int MAX_LOADSTRING = 100;

HINSTANCE instance;
WCHAR windowTitle[MAX_LOADSTRING];
WCHAR windowClass[MAX_LOADSTRING];
Renderer renderer;
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                      _In_opt_ HINSTANCE hPrevInstance,
                      _In_ LPWSTR lpCmdLine,
                      _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE, windowTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_CUBES, windowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
        return FALSE;

    HACCEL accelerator = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CUBES));

    MSG message;
    while (GetMessage(&message, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(message.hwnd, accelerator, &message))
        {
            TranslateMessage(&message);
            DispatchMessage(&message);
        }
    }

    return static_cast<int>(message.wParam);
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW windowClassEx{};
    windowClassEx.cbSize = sizeof(WNDCLASSEX);
    windowClassEx.style = CS_HREDRAW | CS_VREDRAW;
    windowClassEx.lpfnWndProc = WndProc;
    windowClassEx.hInstance = hInstance;
    windowClassEx.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CUBES));
    windowClassEx.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClassEx.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClassEx.lpszMenuName = MAKEINTRESOURCEW(IDC_CUBES);
    windowClassEx.lpszClassName = windowClass;
    windowClassEx.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&windowClassEx);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    instance = hInstance;

    HWND hWnd = CreateWindowW(
        windowClass, windowTitle,
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, // 窗口尺寸固定
        CW_USEDEFAULT, CW_USEDEFAULT,
        WINDOW_WIDTH, WINDOW_HEIGHT + WINDOW_TITLEBARHEIGHT,
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
        return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    GameState* game = reinterpret_cast<GameState*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

    switch (message)
    {
    case WM_CREATE:
    {
        GameState* state = new GameState();
        SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
        renderer.Init(hWnd);
        GameInit(*state, hWnd);
        return 0;
    }
    case WM_ERASEBKGND:
        // 每一帧都会重绘整个客户区，跳过系统背景擦除以避免闪烁
        return 1;
    case WM_KEYDOWN:
        if (game != nullptr)
            GameOnKeyDown(*game, wParam);
        return 0;
    case WM_LBUTTONDOWN:
        if (game != nullptr)
            GameOnLButtonDown(*game, lParam);
        return 0;
    case WM_RBUTTONDOWN:
        if (game != nullptr)
            GameOnRButtonDown(*game, lParam);
        return 0;
    case WM_TIMER:
        if (game != nullptr && wParam == TIMER_GAMETICK)
            GameOnTimer(*game);
        return 0;
    case WM_PAINT:
        if (game != nullptr)
            renderer.Draw(*game);
        else
            ValidateRect(hWnd, nullptr);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDM_ABOUT:
            DialogBox(instance, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
        return 0;
    case WM_DESTROY:
        renderer.Shutdown();
        if (game != nullptr)
        {
            GameShutdown(*game);
            delete game;
            SetWindowLongPtr(hWnd, GWLP_USERDATA, 0);
        }
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
}

// “关于”对话框的消息处理程序
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
