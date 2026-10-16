// Cubes.cpp : 定义应用程序的入口点。
#include "Cubes.h"
using namespace std;

#pragma region 全局变量

#define MAX_LOADSTRING 100

// 全局变量：
HINSTANCE hInst;                     // 当前实例
WCHAR szTitle[MAX_LOADSTRING];       // 标题栏文本
WCHAR szWindowClass[MAX_LOADSTRING]; // 主窗口类名

// 位图资源：
HBITMAP bmp_Title;           // 标题图像资源

HBITMAP bmp_Help;            // 帮助图像资源
HBITMAP bmp_Settings;        // 设置图像资源
HBITMAP bmp_Save;            // 保存图像资源
HBITMAP bmp_Return;          // 返回图像资源
HBITMAP bmp_SavingButton;    // 存档图像资源
HBITMAP bmp_StartButton;     // 开始按钮图像资源
HBITMAP bmp_EndButton;       // 结束按钮图像资源
HBITMAP bmp_RestartButton;   // 重新开始按钮图像资源
HBITMAP bmp_ContinueButton;  // 继续按钮图像资源


HBITMAP bmp_Score;           // 得分图像资源

HBITMAP bmp_Rock;            // 石头图像资源
HBITMAP bmp_Brick;           // 砖块图像资源
HBITMAP bmp_Gadget;          // 道具图像资源
HBITMAP bmp_Tick;            // 打勾图像资源

HBITMAP bmp_WhiteBackground; // 生成的纯白色背景图像
HBITMAP bmp_GameBackground;  // 生成的游戏背景图像

// 游戏状态：
Stage* currentStage = NULL;             // 当前场景状态
vector<Button*> buttons;                // 按钮
vector<Tick*> ticks;                    // 打勾
Brick* brick = NULL;                    // 砖块
BrickSet* brickset = nullptr;           // 砖块集
BrickSet* pre_brickset;                 // 砖块集展示
Brick* gadget = NULL;                   // 砖块
int base[20][10] = { 0 };               // 固定的砖块
int bgmVolume = VOLUME_INIT;            // 背景音乐音量
int effectVolume = VOLUME_INIT;         // 效果音色音量
int count0 = 0;

// 游戏模式
bool blindmode = false;                 // 盲打模式
bool foolmode = false;                  // 癞子模式

// 时间
clock_t time_start = 0;                 // 时间开始
clock_t time_end = 0;                   // 时间终止
double time_used = 0;                   // 用时

// 速度
int vcount = TIMER_GAMETIMER_ELAPSE / TIMER_LOCTIMER_ELAPSE;

// 保存
//vector<FILE*> files;
FILE* file[3] = { 0 };                  // 存档
FILE* fp = 0;                           // 活动存档指针
int savingIndex = 0;                    // 编号

// 积分
int score = 0;                  // 初始化
int single_point = 100;         // 单行消除积分
int magnify_point = 2;          // 多行消除倍率

// 砖块组形状：
const int shape_all[7][4][16] = {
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

// 标签
bool flag = false;
bool cnt = false;

// 键盘：
bool keyUpDown = false;    // 上
bool keyDownDown = false;  // 下
bool keyLeftDown = false;  // 左
bool keyRightDown = false; // 右
bool keySpaceDown = false; // Space
bool keyESCDown = false;   // ESC
bool keyJdown = false;     // J
bool keyKdown = false;     // K
bool keyLdown = false;     // L

// 鼠标：
int mouseX = 0;         // 鼠标X坐标
int mouseY = 0;         // 鼠标Y坐标
bool LmouseDown = false; // 鼠标左键按下
bool RmouseDown = false; // 鼠标右键按下

#pragma endregion

#pragma region Win32程序框架

// 此代码模块中包含的函数的前向声明:
ATOM MyRegisterClass(HINSTANCE hInstance);
BOOL InitInstance(HINSTANCE, int);
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // 初始化全局字符串
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_CUBES, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 执行应用程序初始化:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CUBES));

    MSG msg;

    // 主消息循环:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

//
//  函数: MyRegisterClass()
//
//  目标: 注册窗口类。
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex{};

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CUBES));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_CUBES);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   函数: InitInstance(HINSTANCE, int)
//
//   目标: 保存实例句柄并创建主窗口
//
//   注释:
//
//        在此函数中，我们在全局变量中保存实例句柄并
//        创建和显示主程序窗口。
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // 将实例句柄存储在全局变量中

    HWND hWnd = CreateWindowW(
        szWindowClass, szTitle,
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX, // 设置窗口样式，不可改变大小，不可最大化
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        WINDOW_WIDTH,
        WINDOW_HEIGHT + WINDOW_TITLEBARHEIGHT,
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

//
//  函数: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  目标: 处理主窗口的消息。
//
//  WM_CREATE   - 处理窗口创建事件
//  WM_TIMER    - 处理定时器TimeOut事件
//  WM_PAINT    - 绘制主窗口
//  WM_COMMAND  - 处理应用程序菜单
//  WM_DESTROY  - 发送退出消息并返回
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        // 初始化游戏窗体
        InitGame(hWnd, wParam, lParam);
    }
    break;
    case WM_KEYDOWN:
    {
        // 键盘按下事件
        KeyDown(hWnd, wParam, lParam);
    }
    break;
    case WM_KEYUP:
    {
        // 键盘松开事件
        KeyUp(hWnd, wParam, lParam);
    }
    break;
    case WM_MOUSEMOVE:
    {
        // 鼠标移动事件
        MouseMove(hWnd, wParam, lParam);
    }
    break;
    case WM_LBUTTONDOWN:
    {
        // 鼠标左键按下事件
        LButtonDown(hWnd, wParam, lParam);
    }
    break;
    case WM_LBUTTONUP:
    {
        // 鼠标左键松开事件
        LButtonUp(hWnd, wParam, lParam);
    }
    break;
    case WM_RBUTTONDOWN:
    {
        // 鼠标右键按下事件
        RButtonDown(hWnd, wParam, lParam);
    }
    break;
    case WM_RBUTTONUP:
    {
        // 鼠标右键松开事件
        RButtonUp(hWnd, wParam, lParam);
    }
    break;
    case WM_TIMER:
    {
        if (wParam == TIMER_GAMETIMER) {
            // 判断游戏是否暂停
            if (currentStage != NULL && !currentStage->pause)
            {
                GameUpdate(hWnd, wParam, lParam);
            }
        }
        else if (wParam == TIMER_PAINTTIMER) {
            // 判断游戏是否暂停
            if (currentStage != NULL)
            {
                PaintUpdate(hWnd, wParam, lParam);
            }
        }
        else if (wParam == TIMER_LOCTIMER) {
            // 判断游戏是否暂停
            if (currentStage != NULL && !currentStage->pause)
            {
                LocUpdate(hWnd, wParam, lParam);
            }
        }
    }
    break;
    case WM_PAINT:
    {
        // 绘图
        Paint(hWnd);
    }
    break;

    // TODO：其他消息
    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // 分析菜单选择:
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_DESTROY:
    {
        CleanUp();
        // 窗口退出
        PostQuitMessage(0);
    }
    break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// “关于”框的消息处理程序。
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

#pragma endregion

#pragma region 事件处理函数

// 初始化游戏窗体函数
void InitGame(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    srand((unsigned int)time(0));
    // 加载图像资源
    bmp_Title = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_TITLE));

    bmp_Help = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_HELP));
    bmp_Settings = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_SETTINGS));
    bmp_Return = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_RETURN));
    bmp_Save = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_SAVE));
    bmp_StartButton = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_START));
    bmp_RestartButton = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_RESTART));
    bmp_ContinueButton = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_CONTINUE));
    bmp_EndButton = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_GAMEOVER));
    bmp_SavingButton = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_SAVING));


    bmp_Score = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_SCORE));

    bmp_Rock = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_ROCK));
    bmp_Brick = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_BRICK));
    bmp_Gadget = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_GADGET));
    bmp_Tick = LoadBitmap(((LPCREATESTRUCT)lParam)->hInstance, MAKEINTRESOURCE(IDB_BITMAP_TICK));

    bmp_WhiteBackground = CreateSolidBackground(hWnd, RGB(255, 255, 255));
    bmp_GameBackground = CreateGameBackground(hWnd);

    // 初始化保存资源
    char command[100] = { 0 };
    for (int k = 0; k < 3; k++) {
        sprintf_s(command, "sav\\saving%d.txt", k + 1);
        file[k] = fopen(command, "r");
        if (file[k] == NULL) {
            file[k] = fopen(command, "w");
            for (int i = 0; i < 20; i++) {
                for (int j = 0; j < 10; j++) {
                    fprintf(file[k], "%d ", 0);
                }
                fprintf(file[k], "\n");
            }
            fprintf(file[k], "%d %.2f %d %d %d", score, (double)0, bgmVolume, effectVolume, vcount);
            file[k] = fopen(command, "r");
        }
    }
    /*file[0] = fopen("sav\\saving1.txt", "r");
    file[1] = fopen("sav\\saving2.txt", "r");
    file[2] = fopen("sav\\saving3.txt", "r");*/

    // 初始化开始场景
    InitStage(hWnd, STAGE_START);

    // 初始化主计时器
    SetTimer(hWnd, TIMER_PAINTTIMER, TIMER_PAINTTIMER_ELAPSE, NULL);
    SetTimer(hWnd, TIMER_GAMETIMER, TIMER_GAMETIMER_ELAPSE, NULL);
    SetTimer(hWnd, TIMER_LOCTIMER, TIMER_LOCTIMER_ELAPSE, NULL);
}

// 键盘按下事件处理函数
void KeyDown(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    switch (wParam)
    {
    case 0x57:  // W
    case VK_UP: // 方向键上
        keyUpDown = true;
        break;
    case 0x53:    // S
    case VK_DOWN: // 方向键下
        keyDownDown = true;
        break;
    case 0x41:    // A
    case VK_LEFT: // 方向键左
        keyLeftDown = true;
        break;
    case 0x44:     // D
    case VK_RIGHT: // 方向键右
        keyRightDown = true;
        break;
    case 0x1B:     // ESC
        keyESCDown = true;
        break;
    case 0x20:     // Space
        keySpaceDown = true;
        break;
    case 0x4A:     // J
        keyJdown = true;
        break;
    case 0x4B:     // K
        keyKdown = true;
        break;
    case 0x4C:     // L
        keyLdown = true;
        break;


        // TODO：其他按键
    default:
        break;
    }
}

// 键盘松开事件处理函数
void KeyUp(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    switch (wParam)
    {
    case 0x57:  // W
    case VK_UP: // 方向键上
        keyUpDown = false;
        break;
    case 0x53:    // S
    case VK_DOWN: // 方向键下
        keyDownDown = false;
        break;
    case 0x41:    // A
    case VK_LEFT: // 方向键左
        keyLeftDown = false;
        break;
    case 0x44:     // D
    case VK_RIGHT: // 方向键右
        keyRightDown = false;
        break;
    case 0x1B:     // ESC
        keyESCDown = false;
        break;
    case 0x20:     // Space
        keySpaceDown = false;
        break;
    case 0x4A:     // J
        keyJdown = false;
        break;
    case 0x4B:     // K
        keyKdown = false;
        break;
    case 0x4C:     // L
        keyLdown = false;
        break;

        // TODO：其他按键
    default:
        break;
    }
}

// 鼠标移动事件处理函数
void MouseMove(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    mouseX = LOWORD(lParam);
    mouseY = HIWORD(lParam);
}

// 鼠标左键按下事件处理函数
void LButtonDown(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    mouseX = LOWORD(lParam);
    mouseY = HIWORD(lParam);
    LmouseDown = true;

    // 判断鼠标是否点击按钮
    for (int i = 0; i < buttons.size(); i++)
    {
        Button* button = buttons[i];
        if (button->x <= mouseX && button->x + button->width >= mouseX && button->y <= mouseY && button->y + button->height >= mouseY)
        {
            switch (button->buttonID)
            {
            case BUTTON_STARTGAME_ID:
                if (foolmode)InitStage(hWnd, STAGE_GAME_FOOL);
                else InitStage(hWnd, STAGE_GAME);
                break;
            case BUTTON_RESTARTGAME_ID:
                for (int i = 0; i < 20; i++) {
                    for (int j = 0; j < 10; j++) {
                        SafeBase(i, j) = 0;
                    }
                }
                score = 0;
                time_used = 0;
                if (foolmode)InitStage(hWnd, STAGE_GAME_FOOL);
                else InitStage(hWnd, STAGE_GAME);
                break;
            case BUTTON_CONTINUEGAME_ID:
                if (foolmode)InitStage(hWnd, STAGE_GAME_FOOL);
                else InitStage(hWnd, STAGE_GAME);
                break;
            case BUTTON_ENDGAME_ID:
                InitStage(hWnd, STAGE_START);
                break;
            case BUTTON_SETTINGS_ID:
                InitStage(hWnd, STAGE_SETTINGS);
                break;
            case BUTTON_HELP_ID:
                InitStage(hWnd, STAGE_HELP);
                break;
            case BUTTON_SAVE_ID:
                InitStage(hWnd, STAGE_SAVINGS);
                break;
            case BUTTON_RETURN_ID:
                InitStage(hWnd, STAGE_START);
                break;
            case BUTTON_BGMPLUS_ID:
                if (bgmVolume < 1000)SetVolume(bgmVolume += VOLUME_VAR, 0);
                break;
            case BUTTON_BGMMINUS_ID:
                if (bgmVolume > 0)SetVolume(bgmVolume -= VOLUME_VAR, 0);
                break;
            case BUTTON_EFFECTPLUS_ID:
                if (effectVolume < 1000)SetVolume(effectVolume += VOLUME_VAR, 1);
                break;
            case BUTTON_EFFECTMINUS_ID:
                if (effectVolume > 0)SetVolume(effectVolume -= VOLUME_VAR, 1);
                break;
            case BUTTON_SINGPOINTRATEPLUS_ID:
                if (single_point < 1000)single_point += 50;
                break;
            case BUTTON_SINGPOINTRATEMINUS_ID:
                if (single_point > 50)single_point -= 50;
                break;
            case BUTTON_MAGPOINTRATEPLUS_ID:
                if (magnify_point < 8)magnify_point += 1;
                break;
            case BUTTON_MAGPOINTRATEMINUS_ID:
                if (magnify_point > 1)magnify_point -= 1;
                break;
            case BUTTON_SPEEDMINUS_ID:
                if (vcount < 35)vcount++;
                break;
            case BUTTON_SPEEDPLUS_ID:
                if (vcount > 5)vcount--;
                break;
            case BUTTON_SAVINGS1_ID:
                savingIndex = 0;
                ExecuteSavings(hWnd, savingIndex, 2);
                break;
            case BUTTON_SAVINGS2_ID:
                savingIndex = 1;
                ExecuteSavings(hWnd, savingIndex, 2);
                break;
            case BUTTON_SAVINGS3_ID:
                savingIndex = 2;
                ExecuteSavings(hWnd, savingIndex, 2);
                break;
            case BUTTON_DOWN_ID:
                keyDownDown = true;
                break;
            case BUTTON_LEFT_ID:
                keyLeftDown = true;
                break;
            case BUTTON_RIGHT_ID:
                keyRightDown = true;
                break;
            case BUTTON_UP_ID:
                keyUpDown = true;
                break;
                // TODO: 其他按钮
            default:
                break;
            }
        }
    }

    // 判断鼠标是否点击打勾
    for (int i = 0; i < ticks.size(); i++)
    {
        Tick* tick = ticks[i];
        if (tick->x <= mouseX && tick->x + tick->width >= mouseX && tick->y <= mouseY && tick->y + tick->height >= mouseY)
        {
            switch (tick->tickID)
            {
            case BUTTON_TICK_BLINDMODE_ID:
                tick->state = 1 - tick->state;
                blindmode = tick->state;
                break;
            case BUTTON_TICK_FOOLMODE_ID:
                tick->state = 1 - tick->state;
                foolmode = tick->state;
                break;

                // TODO: 其他按钮
            default:
                break;
            }
        }
    }
}

// 鼠标左键松开事件处理函数
void LButtonUp(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    mouseX = LOWORD(lParam);
    mouseY = HIWORD(lParam);
    LmouseDown = false;
}

// 鼠标右键按下事件处理函数
void RButtonDown(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    mouseX = LOWORD(lParam);
    mouseY = HIWORD(lParam);
    RmouseDown = true;

    // 判断鼠标是否点击按钮
    for (int i = 0; i < buttons.size(); i++)
    {
        Button* button = buttons[i];
        if (button->x <= mouseX && button->x + button->width >= mouseX && button->y <= mouseY && button->y + button->height >= mouseY)
        {
            switch (button->buttonID)
            {
            case BUTTON_SAVINGS1_ID:
                savingIndex = BUTTON_SAVINGS1_ID - BUTTON_SAVINGS1_ID;
                ExecuteSavings(hWnd, savingIndex, 0);
                break;
            case BUTTON_SAVINGS2_ID:
                savingIndex = BUTTON_SAVINGS2_ID - BUTTON_SAVINGS1_ID;
                ExecuteSavings(hWnd, savingIndex, 0);
                break;
            case BUTTON_SAVINGS3_ID:
                savingIndex = BUTTON_SAVINGS3_ID - BUTTON_SAVINGS1_ID;
                ExecuteSavings(hWnd, savingIndex, 0);
                break;
            case BUTTON_DOWN_ID:
                keySpaceDown = true;
                break;

                // TODO: 其他按钮
            default:
                break;
            }
        }
    }
}

// 鼠标右键松开事件处理函数
void RButtonUp(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    mouseX = LOWORD(lParam);
    mouseY = HIWORD(lParam);
    RmouseDown = false;
}

// 定时器事件处理函数
void GameUpdate(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    // 状态更新
    switch (currentStage->stageID)
    {
    case STAGE_START:
        break;
    case STAGE_GAME:
    {
        UpdateBrickSetDown(hWnd);
    }
    break;
    case STAGE_GAME_FOOL:
    {
        UpdateGadgetDown(hWnd);
        UpdateBrickSetDown(hWnd);
    }
    break;
    case STAGE_OVER:
        break;

        // TODO：添加多个游戏场景
    default:
        break;
    }

    // 刷新显示
    InvalidateRect(hWnd, NULL, FALSE);
}

// 定时器事件处理函数
void PaintUpdate(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    // 状态更新
    switch (currentStage->stageID)
    {
    case STAGE_START:
        break;
    case STAGE_GAME:
    {
        UpdateBrickSet(hWnd);
    }
    break;
    case STAGE_GAME_FOOL:
    {
        UpdateGadget(hWnd);
        UpdateBrickSet(hWnd);
    }
    break;
    case STAGE_OVER:
        break;

        // TODO：添加多个游戏场景
    default:
        break;
    }

    // 刷新显示
    InvalidateRect(hWnd, NULL, FALSE);
}

// 定时器事件处理更新
void LocUpdate(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    // 状态更新
    switch (currentStage->stageID)
    {
    case STAGE_START:
        break;
    case STAGE_GAME:
    {
        UpdateBrickSetLocation(hWnd);
    }
    break;
    case STAGE_GAME_FOOL:
    {
        UpdateGadgetLocation(hWnd);
        UpdateBrickSetLocation(hWnd);
    }
    break;
    case STAGE_OVER:
        break;

        // TODO：添加多个游戏场景
    default:
        break;
    }

    // 刷新显示
    InvalidateRect(hWnd, NULL, FALSE);
}

#pragma endregion

#pragma region 其它游戏状态处理函数

// 初始化游戏场景函数
void InitStage(HWND hWnd, int stageID)
{
    // 初始化场景实例
    if (currentStage != NULL)
        delete currentStage;
    currentStage = new Stage();
    currentStage->stageID = stageID;

    switch (stageID)
    {
    case STAGE_START:
    {
        // 清除上一局遗留的方块对象，防止内存泄漏
        if (brickset != nullptr) {
            delete brickset;
            brickset = nullptr;
        }
        if (pre_brickset != nullptr) {
            delete pre_brickset;
            pre_brickset = nullptr;
        }
        if (gadget != nullptr) {
            delete gadget;
            gadget = nullptr;
        }
        flag = false;
        currentStage->bg = bmp_WhiteBackground;
        currentStage->pause = false;

        // 关闭音乐
        StopAudio("mp3_proceed");
        PlayAudioAsync("res\\mp3\\Game_init_bgm.mp3", "mp3_init", bgmVolume, true);

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 删除旧的打勾
        for (size_t i = 0; i < ticks.size(); i++)
        {
            Tick* tick = ticks[i];
            delete tick;
        }
        ticks.clear();

        // 添加新的开始按钮
        Button* startButton = CreateButton(
            BUTTON_STARTGAME_ID, bmp_StartButton,
            BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y,
            BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT,
            460, 200);
        buttons.push_back(startButton);

        // 添加新的帮助按钮
        Button* helpButton = CreateButton(
            BUTTON_HELP_ID, bmp_Help,
            BUTTON_HELP_X, BUTTON_HELP_Y,
            BUTTON_HELP_WIDTH, BUTTON_HELP_HEIGHT,
            70, 70);
        buttons.push_back(helpButton);

        // 添加新的设置按钮
        Button* settingsButton = CreateButton(
            BUTTON_SETTINGS_ID, bmp_Settings,
            BUTTON_HELP_X, BUTTON_HELP_Y - BUTTON_HELP_HEIGHT - 10,
            BUTTON_HELP_WIDTH, BUTTON_HELP_HEIGHT,
            70, 70);
        buttons.push_back(settingsButton);

        // 添加新的存档按钮
        Button* saveButton = CreateButton(
            BUTTON_SAVE_ID, bmp_Save,
            BUTTON_HELP_X, BUTTON_HELP_Y - 2 * BUTTON_HELP_HEIGHT - 20,
            BUTTON_HELP_WIDTH, BUTTON_HELP_HEIGHT,
            70, 70);
        buttons.push_back(saveButton);
    }
    break;
    case STAGE_GAME:
    {
        // 关闭音乐
        StopAudio("mp3_init");
        PlayAudioAsync("res\\mp3\\Game_proceed_bgm.mp3", "mp3_proceed", bgmVolume, true);

        currentStage->bg = bmp_GameBackground;
        currentStage->pause = false;

        // 时间
        time_start = clock();

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 添加新的得分按钮
        /*Button* scoreButton = CreateButton(
            BUTTON_SCORE_ID, bmp_Score,
            BUTTON_SCORE_X, BUTTON_SCORE_Y,
            BUTTON_SCORE_WIDTH, BUTTON_SCORE_HEIGHT,
            70, 70);
        buttons.push_back(scoreButton);*/

        // 添加新的方向键按钮（用 GDI 直接绘制箭头）
        Button* downButton = CreateButton(
            BUTTON_DOWN_ID, NULL,
            BUTTON_DOWN_X, BUTTON_DOWN_Y,
            BUTTON_DOWN_WIDTH, BUTTON_DOWN_HEIGHT,
            70, 50);
        downButton->drawType = BUTTON_DRAW_DOWN;
        buttons.push_back(downButton);

        Button* leftButton = CreateButton(
            BUTTON_LEFT_ID, NULL,
            BUTTON_DOWN_X - BUTTON_DOWN_WIDTH - 5, BUTTON_DOWN_Y,
            BUTTON_DOWN_WIDTH, BUTTON_DOWN_HEIGHT,
            70, 50);
        leftButton->drawType = BUTTON_DRAW_LEFT;
        buttons.push_back(leftButton);

        Button* rightButton = CreateButton(
            BUTTON_RIGHT_ID, NULL,
            BUTTON_DOWN_X + BUTTON_DOWN_WIDTH + 5, BUTTON_DOWN_Y,
            BUTTON_DOWN_WIDTH, BUTTON_DOWN_HEIGHT,
            70, 50);
        rightButton->drawType = BUTTON_DRAW_RIGHT;
        buttons.push_back(rightButton);

        Button* upButton = CreateButton(
            BUTTON_UP_ID, NULL,
            BUTTON_DOWN_X, BUTTON_DOWN_Y - BUTTON_DOWN_HEIGHT -5,
            BUTTON_DOWN_WIDTH, BUTTON_DOWN_HEIGHT,
            70, 50);
        upButton->drawType = BUTTON_DRAW_UP;
        buttons.push_back(upButton);

        // 随机化，生成新砖块组
        if (brickset == nullptr) {
            if (pre_brickset != nullptr) {
                delete pre_brickset;
                pre_brickset = nullptr;
            }
            brickset = CreateBrickSet(bmp_Brick, random(7), -3, random(7), random(4));
        }
        else {
            if (brickset != pre_brickset) {
                delete brickset;
            }
            brickset = pre_brickset;
            brickset->cell_x = BRICK_COLUMNS / 2;
            brickset->cell_y = -3;
        }
        pre_brickset = CreateBrickSet(bmp_Brick, BRICK_COLUMNS + 4, 20, random(7), random(4));
    }
    break;
    case STAGE_GAME_FOOL:
    {
        // 关闭音乐
        StopAudio("mp3_init");
        PlayAudioAsync("res\\mp3\\Game_foolmode_bgm.mp3", "mp3_proceed", bgmVolume, true);

        currentStage->bg = bmp_GameBackground;
        currentStage->pause = false;

        // 时间
        time_start = clock();

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 添加新的得分按钮
        /*Button* scoreButton = CreateButton(
            BUTTON_SCORE_ID, bmp_Score,
            BUTTON_SCORE_X, BUTTON_SCORE_Y,
            BUTTON_SCORE_WIDTH, BUTTON_SCORE_HEIGHT,
            70, 70);
        buttons.push_back(scoreButton);*/

        // 随机化，生成新砖块组
        if (brickset == nullptr) {
            if (pre_brickset != nullptr) {
                delete pre_brickset;
                pre_brickset = nullptr;
            }
            brickset = CreateBrickSet(bmp_Brick, random(7), -3, random(7), random(4));
        }
        else {
            if (brickset != pre_brickset) {
                delete brickset;
            }
            brickset = pre_brickset;
            brickset->cell_x = random(7);
            brickset->cell_y = -3;
        }
        pre_brickset = CreateBrickSet(bmp_Brick, BRICK_COLUMNS + 4, 20, random(7), random(4));
    }
    break;
    case STAGE_OVER:
    {
        // 关闭音乐
        StopAudio("mp3_proceed");

        currentStage->bg = bmp_WhiteBackground;
        currentStage->pause = false;

        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                SafeBase(i, j) = 0;
            }
        }

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 删除旧的砖块
        if (brickset != nullptr) {
            delete brickset;
            brickset = nullptr;
        }

        // 添加新的结束按钮
        Button* endButton = CreateButton(
            BUTTON_ENDGAME_ID, bmp_EndButton,
            BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y,
            BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT,
            460, 200);
        buttons.push_back(endButton);

        // 添加新的返回按钮
        Button* returnButton = CreateButton(
            BUTTON_RETURN_ID, bmp_Return,
            BUTTON_RETURN_X, BUTTON_RETURN_Y,
            BUTTON_RETURN_WIDTH, BUTTON_RETURN_HEIGHT,
            70, 70);
        buttons.push_back(returnButton);
    }
    break;
    case STAGE_PAUSE:
    {
        // 关闭音乐
        StopAudio("mp3_proceed");

        currentStage->bg = bmp_WhiteBackground;
        currentStage->pause = false;

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 删除旧的砖块
        if (brickset != nullptr) {
            delete brickset;
            brickset = nullptr;
        }

        // 添加新的重新开始按钮
        Button* restartButton = CreateButton(
            BUTTON_RESTARTGAME_ID, bmp_RestartButton,
            BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y + (BUTTON_STARTGAME_HEIGHT / 2),
            BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT,
            460, 200);
        buttons.push_back(restartButton);

        // 添加新的继续按钮
        Button* continueButton = CreateButton(
            BUTTON_CONTINUEGAME_ID, bmp_ContinueButton,
            BUTTON_STARTGAME_X, BUTTON_STARTGAME_Y - (BUTTON_STARTGAME_HEIGHT / 2) - 40,
            BUTTON_STARTGAME_WIDTH, BUTTON_STARTGAME_HEIGHT,
            460, 200);
        buttons.push_back(continueButton);

        // 添加新的返回按钮
        Button* returnButton = CreateButton(
            BUTTON_RETURN_ID, bmp_Return,
            BUTTON_RETURN_X, BUTTON_RETURN_Y,
            BUTTON_RETURN_WIDTH, BUTTON_RETURN_HEIGHT,
            70, 70);
        buttons.push_back(returnButton);
    }
    break;
    case STAGE_HELP:
    {
        currentStage->bg = bmp_WhiteBackground;
        currentStage->pause = false;

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 添加新的返回按钮
        Button* returnButton = CreateButton(
            BUTTON_RETURN_ID, bmp_Return,
            BUTTON_RETURN_X, BUTTON_RETURN_Y,
            BUTTON_RETURN_WIDTH, BUTTON_RETURN_HEIGHT,
            70, 70);
        buttons.push_back(returnButton);
    }
    break;
    case STAGE_SETTINGS:
    {
        currentStage->bg = bmp_WhiteBackground;
        currentStage->pause = false;

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 删除旧的打勾
        for (size_t i = 0; i < ticks.size(); i++)
        {
            Tick* tick = ticks[i];
            delete tick;
        }
        ticks.clear();

        // 添加新的返回按钮
        Button* returnButton = CreateButton(
            BUTTON_RETURN_ID, bmp_Return,
            BUTTON_RETURN_X, BUTTON_RETURN_Y,
            BUTTON_RETURN_WIDTH, BUTTON_RETURN_HEIGHT,
            70, 70);
        buttons.push_back(returnButton);

        // 添加新的各种加减按钮
        Button* bgmPlusButton = CreateButton(
            BUTTON_BGMPLUS_ID, NULL,
            BUTTON_BGMPLUS_X, BUTTON_BGMPLUS_Y,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                bgmPlusButton->drawType = BUTTON_DRAW_PLUS;
        buttons.push_back(bgmPlusButton);

        Button* bgmMinusButton = CreateButton(
            BUTTON_BGMMINUS_ID, NULL,
            BUTTON_BGMPLUS_X + BUTTON_BGMPLUS_WIDTH + 35, BUTTON_BGMPLUS_Y,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                bgmMinusButton->drawType = BUTTON_DRAW_MINUS;
        buttons.push_back(bgmMinusButton);

        Button* effectPlusButton = CreateButton(
            BUTTON_EFFECTPLUS_ID, NULL,
            BUTTON_BGMPLUS_X, BUTTON_BGMPLUS_Y + BUTTON_BGMPLUS_HEIGHT + 35,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                effectPlusButton->drawType = BUTTON_DRAW_PLUS;
        buttons.push_back(effectPlusButton);

        Button* effectMinusButton = CreateButton(
            BUTTON_EFFECTMINUS_ID, NULL,
            BUTTON_BGMPLUS_X + BUTTON_BGMPLUS_WIDTH + 35, BUTTON_BGMPLUS_Y + BUTTON_BGMPLUS_HEIGHT + 35,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                effectMinusButton->drawType = BUTTON_DRAW_MINUS;
        buttons.push_back(effectMinusButton);

        Button* singulerPointRatePlusButton = CreateButton(
            BUTTON_SINGPOINTRATEPLUS_ID, NULL,
            BUTTON_BGMPLUS_X, BUTTON_BGMPLUS_Y + 2 * BUTTON_BGMPLUS_HEIGHT + 70,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                singulerPointRatePlusButton->drawType = BUTTON_DRAW_PLUS;
        buttons.push_back(singulerPointRatePlusButton);

        Button* singulerPointRateMinusButton = CreateButton(
            BUTTON_SINGPOINTRATEMINUS_ID, NULL,
            BUTTON_BGMPLUS_X + BUTTON_BGMPLUS_WIDTH + 35, BUTTON_BGMPLUS_Y + 2 * BUTTON_BGMPLUS_HEIGHT + 70,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                singulerPointRateMinusButton->drawType = BUTTON_DRAW_MINUS;
        buttons.push_back(singulerPointRateMinusButton);

        Button* magnifyPointRatePlusButton = CreateButton(
            BUTTON_MAGPOINTRATEPLUS_ID, NULL,
            BUTTON_BGMPLUS_X, BUTTON_BGMPLUS_Y + 3 * BUTTON_BGMPLUS_HEIGHT + 105,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                magnifyPointRatePlusButton->drawType = BUTTON_DRAW_PLUS;
        buttons.push_back(magnifyPointRatePlusButton);

        Button* magnifyPointRateMinusButton = CreateButton(
            BUTTON_MAGPOINTRATEMINUS_ID, NULL,
            BUTTON_BGMPLUS_X + BUTTON_BGMPLUS_WIDTH + 35, BUTTON_BGMPLUS_Y + 3 * BUTTON_BGMPLUS_HEIGHT + 105,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                magnifyPointRateMinusButton->drawType = BUTTON_DRAW_MINUS;
        buttons.push_back(magnifyPointRateMinusButton);

        Button* speedPlusButton = CreateButton(
            BUTTON_SPEEDPLUS_ID, NULL,
            BUTTON_BGMPLUS_X, BUTTON_BGMPLUS_Y + 4 * BUTTON_BGMPLUS_HEIGHT + 140,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                speedPlusButton->drawType = BUTTON_DRAW_PLUS;
        buttons.push_back(speedPlusButton);

        Button* speedMinusButton = CreateButton(
            BUTTON_SPEEDMINUS_ID, NULL,
            BUTTON_BGMPLUS_X + BUTTON_BGMPLUS_WIDTH + 35, BUTTON_BGMPLUS_Y + 4 * BUTTON_BGMPLUS_HEIGHT + 140,
            BUTTON_BGMPLUS_WIDTH, BUTTON_BGMPLUS_HEIGHT,
            420, 420);
                speedMinusButton->drawType = BUTTON_DRAW_MINUS;
        buttons.push_back(speedMinusButton);

        // 添加新的打勾按钮
        Tick* blindModeTick = CreateTick(
            BUTTON_TICK_BLINDMODE_ID, bmp_Tick,
            BUTTON_TICK_X, BUTTON_TICK_Y,
            BUTTON_TICK_WIDTH, BUTTON_TICK_HEIGHT,
            140, 70, blindmode);
        ticks.push_back(blindModeTick);

        Tick* foolModeTick = CreateTick(
            BUTTON_TICK_FOOLMODE_ID, bmp_Tick,
            BUTTON_TICK_X + 250, BUTTON_TICK_Y,
            BUTTON_TICK_WIDTH, BUTTON_TICK_HEIGHT,
            140, 70, foolmode);
        ticks.push_back(foolModeTick);
    }
    break;
    case STAGE_SAVINGS:
    {
        currentStage->bg = bmp_WhiteBackground;
        currentStage->pause = false;

        // 删除旧的按钮
        for (size_t i = 0; i < buttons.size(); i++)
        {
            Button* button = buttons[i];
            delete button;
        }
        buttons.clear();

        // 添加新的返回按钮
        Button* returnButton = CreateButton(
            BUTTON_RETURN_ID, bmp_Return,
            BUTTON_RETURN_X, BUTTON_RETURN_Y,
            BUTTON_RETURN_WIDTH, BUTTON_RETURN_HEIGHT,
            70, 70);
        buttons.push_back(returnButton);

        // 添加新的存档按钮
        Button* saveButton1 = CreateButton(
            BUTTON_SAVINGS1_ID, bmp_SavingButton,
            BUTTON_SAVINGS_X, BUTTON_SAVINGS_Y - BUTTON_SAVINGS_HEIGHT - 15,
            BUTTON_SAVINGS_WIDTH, BUTTON_SAVINGS_HEIGHT,
            230, 100);
        buttons.push_back(saveButton1);

        Button* saveButton2 = CreateButton(
            BUTTON_SAVINGS2_ID, bmp_SavingButton,
            BUTTON_SAVINGS_X, BUTTON_SAVINGS_Y,
            BUTTON_SAVINGS_WIDTH, BUTTON_SAVINGS_HEIGHT,
            230, 100);
        buttons.push_back(saveButton2);

        Button* saveButton3 = CreateButton(
            BUTTON_SAVINGS3_ID, bmp_SavingButton,
            BUTTON_SAVINGS_X, BUTTON_SAVINGS_Y + BUTTON_SAVINGS_HEIGHT + 15,
            BUTTON_SAVINGS_WIDTH, BUTTON_SAVINGS_HEIGHT,
            230, 100);
        buttons.push_back(saveButton3);
    }
    break;

    // TODO：添加多个游戏场景
    default:
        break;
    }
    // 刷新显示
    InvalidateRect(hWnd, NULL, FALSE);
}

// 添加按钮函数
Button* CreateButton(int buttonID, HBITMAP img, int x, int y, int width, int height, int originwidth, int originheight)
{
    Button* button = new Button();
    button->buttonID = buttonID;
    button->img = img;
    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
    button->originwidth = originwidth;
    button->originheight = originheight;
    button->drawType = BUTTON_DRAW_IMAGE;
    return button;
}

Tick* CreateTick(int tickID, HBITMAP img, int x, int y, int width, int height, int originwidth, int originheight, bool state)
{
   Tick* tick = new Tick();
    tick->tickID = tickID;
    tick->img = img;
    tick->x = x;
    tick->y = y;
    tick->width = width;
    tick->height = height;
    tick->originwidth = originwidth;
    tick->originheight = originheight;
    tick->state = state;
    return tick;
}

// 添加砖块函数
Brick* CreateBrick(HBITMAP img, int id, int x, int y)
{
    Brick* brick = new Brick();
    brick->img = img;
    brick->id = id;
    brick->cell_x = x;
    brick->cell_y = y;
    return brick;
}

// 添加砖块集函数
BrickSet* CreateBrickSet(HBITMAP img, int x, int y, int SHAPE_ID, int ORIENT_ID)
{
    BrickSet* brickset = new BrickSet();
    brickset->img = img;
    brickset->cell_x = x;
    brickset->cell_y = y;
    brickset->shape_id = SHAPE_ID;
    brickset->orient_id = ORIENT_ID;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            brickset->shape[i][j] = shape_all[SHAPE_ID][ORIENT_ID][4 * i + j];
        }
    }
    return brickset;
}

// 刷新砖块状态函数

// 带边界检查的砖块数组访问：越界时读写落到临时变量，避免未定义行为
int g_baseDummy = 0;
int& SafeBase(int y, int x) {
    if (y < 0 || y >= 20 || x < 0 || x >= 10) {
        g_baseDummy = 0;
        return g_baseDummy;
    }
    return base[y][x];
}

void StopAudio(const char* alias)
{
    char command[128] = { 0 };
    sprintf_s(command, "close %s", alias);
    mciSendStringA(command, NULL, 0, NULL);
}

bool PlayAudioAsync(const char* path, const char* alias, int volume, bool repeat)
{
    char command[1000] = { 0 };
    StopAudio(alias);
    sprintf_s(command, "open \"%s\" type mpegvideo alias %s", path, alias);
    if (mciSendStringA(command, NULL, 0, NULL) != 0) {
        return false;
    }

    sprintf_s(command, "setaudio %s volume to %d", alias, volume);
    if (mciSendStringA(command, NULL, 0, NULL) != 0) {
        StopAudio(alias);
        return false;
    }

    sprintf_s(command, "play %s%s", alias, repeat ? " repeat" : "");
    if (mciSendStringA(command, NULL, 0, NULL) != 0) {
        StopAudio(alias);
        return false;
    }
    return true;
}

bool MoveBrickSetDown(BrickSet* currentBrickSet)
{
    currentBrickSet->cell_y++;
    for (int j = 3; j >= 0; j--) {
        for (int i = 3; i >= 0; i--) {
            if (currentBrickSet->shape[j][i]) {
                if (currentBrickSet->cell_y + j > 20 ||
                    (currentBrickSet->cell_y + j > 1 &&
                        SafeBase(currentBrickSet->cell_y + j - 1,
                            currentBrickSet->cell_x + i - 1) > 0)) {
                    currentBrickSet->cell_y--;
                    return true;
                }
            }
        }
    }
    return false;
}

bool MoveBrickDown(Brick* currentBrick)
{
    currentBrick->cell_y++;
    if (currentBrick->cell_y > 20 ||
        (currentBrick->cell_y > 1 &&
            SafeBase(currentBrick->cell_y - 1, currentBrick->cell_x - 1))) {
        currentBrick->cell_y--;
        return true;
    }
    return false;
}

void UpdateGadget(HWND hWnd){
    if (foolmode && gadget != nullptr) {
        if (gadget->cell_y > 20)gadget->cell_y--;
        if (gadget->cell_x < 1)gadget->cell_x++;
        if (gadget->cell_x > 10)gadget->cell_x--;
    }
}

void UpdateGadgetLocation(HWND hWnd)
{
    if ((!flag)&&(gadget != nullptr)) {
        // 位置更新
        if (keyDownDown)
        {
            flag = MoveBrickDown(gadget);
        }
        if (!flag && count0 >= TIMER_GAMETIMER_ELAPSE / TIMER_LOCTIMER_ELAPSE) {
            flag = MoveBrickDown(gadget);
            count0 = 0;
        }
        if (keyLeftDown)
        {
            gadget->cell_x--;
            if (gadget->cell_x < 1)gadget->cell_x = 1;
            if (gadget->cell_y > 1)if (SafeBase(gadget->cell_y - 1, gadget->cell_x - 1))gadget->cell_x++;
        }
        if (keyRightDown)
        {
            gadget->cell_x++;
            if (gadget->cell_x > 10)gadget->cell_x--;
            if (gadget->cell_y > 1)if (SafeBase(gadget->cell_y - 1, gadget->cell_x - 1))gadget->cell_x--;
        }
        if (keySpaceDown)
        {
            while (!flag) {
                flag = MoveBrickDown(gadget);
            }
        }
    }
}

void UpdateGadgetDown(HWND hWnd)
{
    if ((flag)&&(gadget != nullptr)) {

        switch (gadget->id) {
        case 0:
        {
            // 删除行
            for (int k = gadget->cell_y - 1; k > 0; k--) {
                if (k == 0) {
                    for (int i = 0; i < 10; i++) {
                        SafeBase(k, i) = 0;
                    }
                }
                for (int i = 0; i < 10; i++) {
                    SafeBase(k, i) = SafeBase(k - 1, i);
                }
            }

            PlayAudioAsync("res\\mp3\\Effect_J.mp3", "effect1", effectVolume);
        }
        break;
        case 1:
        {
            // 删除列
            for (int j = 0; j < 20; j++) {
                SafeBase(j, gadget->cell_x - 1) = 0;
            }

            PlayAudioAsync("res\\mp3\\Effect_K.mp3", "effect1", effectVolume);
        }
        break;
        case 2:
        {
            // 范围删除
            for (int j = gadget->cell_y - 3; j <= gadget->cell_y + 1; j++) {
                for (int i = gadget->cell_x - 3; i <= gadget->cell_x + 1; i++) {
                    if (i >= 0 && i < 10 && j >= 0 && j < 20) {
                        SafeBase(j, i) = 0;
                    }
                }
            }

            PlayAudioAsync("res\\mp3\\Effect_L.mp3", "effect1", effectVolume);
        }
        break;

        default: break;
        }

        ExecuteSavings(hWnd, savingIndex, 1);

        delete gadget;
        flag = false;
        gadget = NULL;
    }
}

// 刷新砖块集状态函数
void UpdateBrickSet(HWND hWnd)
{
    if ((!flag)&&(gadget == nullptr)) {
        for (int j = 0; j < 4; j++) {
            for (int i = 0; i < 4; i++) {
                if (brickset->shape[j][i]) {
                    if (brickset->cell_x + i < 1)brickset->cell_x++;
                    if (brickset->cell_y > 1)if ((brickset->cell_x + i > 1) && (SafeBase(brickset->cell_y + j - 1, brickset->cell_x + i - 1) > 0))brickset->cell_x++;
                }
                if (brickset->shape[j][3 - i]) {
                    if (brickset->cell_x + 3 - i > 10)brickset->cell_x--;
                    if (brickset->cell_y > 1)if ((brickset->cell_x + 3 - i < 10) && (SafeBase(brickset->cell_y + j - 1, brickset->cell_x + 2 - i) > 0))brickset->cell_x--;
                }
                if (brickset->shape[3 - j][i]) {
                    if (brickset->cell_y + 3 - j > 20)brickset->cell_y--;
                    if (brickset->cell_y > 1)if ((brickset->cell_y + 3 - j < 20) && (SafeBase(brickset->cell_y + 2 - j, brickset->cell_x + i - 1) > 0))brickset->cell_y--;
                }
            }
        }
    }
    if (keyESCDown) {
        InitStage(hWnd, STAGE_PAUSE);
    }

    time_end = clock();
}

void UpdateBrickSetLocation(HWND hWnd)
{
    count0++;
    // 位置更新
    if ((!flag) && (gadget == nullptr)) {
        if (keyUpDown)
        {
            brickset->orient_id = (brickset->orient_id + 1) % 4;
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    brickset->shape[i][j] = shape_all[brickset->shape_id][brickset->orient_id][4 * i + j];
                }
            }
            bool a = false;
            for (int j = 0; j < 4; j++) {
                for (int i = 0; i < 4; i++) {
                    if (brickset->shape[j][i]) {
                        if (brickset->cell_x + i < 1)a = true;
                        if (brickset->cell_y > 1)if ((brickset->cell_x + i > 1) && (SafeBase(brickset->cell_y + j - 1, brickset->cell_x + i - 1) > 0))a = true;
                    }
                    if (brickset->shape[j][3 - i]) {
                        if (brickset->cell_x + 3 - i > 10)a = true;
                        if (brickset->cell_y > 1)if ((brickset->cell_x + 3 - i < 10) && (SafeBase(brickset->cell_y + j - 1, brickset->cell_x + 2 - i) > 0))a = true;
                    }
                    if (brickset->shape[3 - j][i]) {
                        if (brickset->cell_y + 3 - j > 20)a = true;
                        if (brickset->cell_y > 1)if ((brickset->cell_y + 3 - j < 20) && (SafeBase(brickset->cell_y + 2 - j, brickset->cell_x + i - 1) > 0))a = true;
                    }
                }
            }
            if (a) {
                brickset->orient_id = (brickset->orient_id - 1) % 4;
                for (int i = 0; i < 4; i++) {
                    for (int j = 0; j < 4; j++) {
                        brickset->shape[i][j] = shape_all[brickset->shape_id][brickset->orient_id][4 * i + j];
                    }
                }
            }
            keyUpDown = false;
        }
        if (count0 >= vcount) {
            flag = MoveBrickSetDown(brickset);
            count0 = 0;
        }
        else if (keyDownDown)
        {
            flag = MoveBrickSetDown(brickset);
            keyDownDown = false;
        }
        if (keyLeftDown)
        {
            brickset->cell_x--;
            for (int j = 0; j < 4; j++) {
                for (int i = 0; i < 4; i++) {
                    if (brickset->shape[j][i]) {
                        if (brickset->cell_x + i < 1)brickset->cell_x++;
                        if (brickset->cell_y > 1)if ((brickset->cell_x + i > 1) && (SafeBase(brickset->cell_y + j - 1, brickset->cell_x + i - 1) > 0))brickset->cell_x++;
                    }
                }
            }
            keyLeftDown = false;
        }
        if (keyRightDown)
        {
            brickset->cell_x++;
            for (int j = 0; j < 4; j++) {
                for (int i = 3; i >= 0; i--) {
                    if (brickset->shape[j][i]) {
                        if (brickset->cell_x + i > 10)brickset->cell_x--;
                        if (brickset->cell_y > 1)if ((brickset->cell_x + i < 10) && (SafeBase(brickset->cell_y + j - 1, brickset->cell_x + i - 1) > 0))brickset->cell_x--;
                    }
                }
            }
            keyRightDown = false;
        }
        if (keySpaceDown)
        {
            while (!flag) {
                flag = MoveBrickSetDown(brickset);
            }

            // 位置更新音效
            PlayAudioAsync("res\\mp3\\Effect_moveCube.mp3", "effect2", effectVolume);
        }
        keySpaceDown = false;
    }

    if (foolmode) {
        if (keyJdown) {
            if (score >= GADGETJUSE) {
                score -= GADGETJUSE;
                gadget = CreateBrick(bmp_Gadget, 0, random(10) + 1, -3);
            }
        }
        if (keyKdown) {
            if (score >= GADGETKUSE) {
                score -= GADGETKUSE;
                gadget = CreateBrick(bmp_Gadget, 1, random(10) + 1, -3);
            }
        }
        if (keyLdown) {
            if (score >= GADGETLUSE) {
                score -= GADGETLUSE;
                gadget = CreateBrick(bmp_Gadget, 2, random(10) + 1, -3);
            }
        }
    }
}

void UpdateBrickSetDown(HWND hWnd) {
    if ((flag)&&(gadget == nullptr)) {

        // 加分
        score += 10;

        // 存入base
        for (int j = 0; j < 4; j++) {
            for (int i = 0; i < 4; i++) {
                if (brickset->cell_y + j >= 1) {
                    if (brickset->shape[j][i]) {
                        SafeBase(brickset->cell_y + j - 1, brickset->cell_x + i - 1) = brickset->shape_id + 1;
                    }
                }
            }
        }

        // 删除行
        bool temp = true;
        int cnt = 0;
        for (int j = 19; j >= 0; j--) {
            temp = true;
            for (int i = 0; i < 10; i++) {
                if (SafeBase(j, i) == 0) {
                    temp = false;
                    break;
                }
            }
            if (temp) {
                for (int k = j; k > 0; k--) {
                    for (int i = 0; i < 10; i++) {
                        SafeBase(k, i) = SafeBase(k - 1, i);
                    }
                }
                cnt++;
                j++;
            }
        }

        if (cnt) {
            score += single_point * power(magnify_point, cnt - 1);

            PlayAudioAsync("res\\mp3\\Effect_eluminatingRaw.mp3", "effect1", effectVolume);
        }

        ExecuteSavings(hWnd, savingIndex, 1);

        // 判断游戏失败
        //for (int i = 0; i < 10; i++) {
        //    if (SafeBase(0, i) != 0) {
        //        InitStage(hWnd, STAGE_OVER);
        //    }
        //}

        bool over = false;
        for (int j = 0; j < 4; j++) {
            if (over)break;
            for (int i = 0; i < 4; i++) {
                if (brickset->shape[j][i]) {
                    if (brickset->cell_y <= 1) {
                        over = true;
                        break;
                    }
                }
            }
        }

        if (brickset != nullptr) {
            delete brickset;
            brickset = nullptr;
            flag = false;
        }

        if (foolmode && gadget != nullptr) {
            ;
        }
        else {
            brickset = pre_brickset;
            brickset->cell_x = random(7);
            brickset->cell_y = -3;
            pre_brickset = CreateBrickSet(bmp_Brick, BRICK_COLUMNS + 4, 20, random(7), random(4));
        }

        if (over)InitStage(hWnd, STAGE_OVER);
    }
}

void ExecuteSavings(HWND hWnd, int savingIndex, int mode) {
    if (fp != NULL)fclose(fp);
    char command[100] = { 0 };
    sprintf_s(command, "sav\\saving%d.txt", savingIndex + 1);
    switch (mode) {
    case 0:
        fp = fopen(command, "w");
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                fprintf(fp, "%d ", 0);
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "%d %.2lf %d %d %d\n", 0, (double)0, 200, 200, 20);
        fclose(fp);
        break;
    case 1:
        fp = fopen(command, "w");
        for (int j = 0; j < 20; j++) {
            for (int i = 0; i < 10; i++) {
                fprintf(fp, "%d ", SafeBase(j, i));
            }
            fprintf(fp, "\n");
        }
        fprintf(fp, "%d %.2lf %d %d %d\n", score, time_used + ((double)(time_end - time_start) / CLOCKS_PER_SEC), bgmVolume, effectVolume, vcount);
        fclose(fp);
        break;
    case 2:
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                int a = fscanf(file[savingIndex], "%d", &SafeBase(i, j));
            }
        }
        int a = fscanf(file[savingIndex], "%d %lf %d %d %d", &score, &time_used, &bgmVolume, &effectVolume, &vcount);
        fclose(file[savingIndex]);
        file[savingIndex] = fopen(command, "r");
        break;
    }
}

#pragma endregion

#pragma region 绘图函数

// 绘图函数
// 用 GDI 直接绘制形状按钮（方向键、加减号），替代对应位图
void DrawButtonIcon(HDC hdc, Button* button)
{
    int cx = button->x + button->width / 2;
    int cy = button->y + button->height / 2;
    int r = (button->width < button->height ? button->width : button->height) / 2 - 8;
    COLORREF color = RGB(40, 40, 40);

    HPEN hPen = CreatePen(PS_SOLID, 6, color);
    HBRUSH hBrush = CreateSolidBrush(color);
    HGDIOBJ hOldPen = SelectObject(hdc, hPen);
    bool filled = (button->drawType == BUTTON_DRAW_UP || button->drawType == BUTTON_DRAW_DOWN ||
        button->drawType == BUTTON_DRAW_LEFT || button->drawType == BUTTON_DRAW_RIGHT);
    HGDIOBJ hOldBrush = SelectObject(hdc, filled ? (HGDIOBJ)hBrush : GetStockObject(NULL_BRUSH));

    switch (button->drawType)
    {
    case BUTTON_DRAW_UP:
    {
        POINT pts[3] = { { cx, cy - r }, { cx - r, cy + r }, { cx + r, cy + r } };
        Polygon(hdc, pts, 3);
        break;
    }
    case BUTTON_DRAW_DOWN:
    {
        POINT pts[3] = { { cx, cy + r }, { cx - r, cy - r }, { cx + r, cy - r } };
        Polygon(hdc, pts, 3);
        break;
    }
    case BUTTON_DRAW_LEFT:
    {
        POINT pts[3] = { { cx - r, cy }, { cx + r, cy - r }, { cx + r, cy + r } };
        Polygon(hdc, pts, 3);
        break;
    }
    case BUTTON_DRAW_RIGHT:
    {
        POINT pts[3] = { { cx + r, cy }, { cx - r, cy - r }, { cx - r, cy + r } };
        Polygon(hdc, pts, 3);
        break;
    }
    case BUTTON_DRAW_PLUS:
    {
        MoveToEx(hdc, cx - r, cy, NULL);
        LineTo(hdc, cx + r, cy);
        MoveToEx(hdc, cx, cy - r, NULL);
        LineTo(hdc, cx, cy + r);
        break;
    }
    case BUTTON_DRAW_MINUS:
    {
        MoveToEx(hdc, cx - r, cy, NULL);
        LineTo(hdc, cx + r, cy);
        break;
    }
    default:
        break;
    }

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hBrush);
    DeleteObject(hPen);
}

void Paint(HWND hWnd)
{
    // 开始绘制
    PAINTSTRUCT ps;
    HDC hdc_window = BeginPaint(hWnd, &ps);

    // 创建缓存
    HDC hdc_memBuffer = CreateCompatibleDC(hdc_window);
    HDC hdc_loadBmp = CreateCompatibleDC(hdc_window);

    // 初始化缓存
    HBITMAP blankBmp = CreateCompatibleBitmap(hdc_window, WINDOW_WIDTH, WINDOW_HEIGHT);
    SelectObject(hdc_memBuffer, blankBmp);

    // 绘制背景到缓存
    SelectObject(hdc_loadBmp, currentStage->bg);
    BitBlt(hdc_memBuffer, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);

    // 按场景分类绘制内容到缓存
    switch (currentStage->stageID)
    {
    case STAGE_START:
    {
        // 绘制标题
        SelectObject(hdc_loadBmp, bmp_Title);
        TransparentBlt(
            hdc_memBuffer, 12, 0,
            675, 250,
            hdc_loadBmp, 0, 0, 675, 250,
            RGB(255, 255, 255));

        // 绘制开始界面提示文字

        // 创建一个字体，设置高度为 25（单位是逻辑单元）
        HFONT hFont = CreateFont(
            25,                       // 字体高度
            0,                        // 字体宽度（0 表示自动计算）
            0,                        // 字体的倾斜角度
            0,                        // 字体的基线倾斜角度
            FW_NORMAL,                // 字体的粗细
            FALSE,                    // 是否斜体
            FALSE,                    // 是否下划线
            FALSE,                    // 是否删除线
            DEFAULT_CHARSET,          // 字符集
            OUT_DEFAULT_PRECIS,       // 输出精度
            CLIP_DEFAULT_PRECIS,      // 剪裁精度
            DEFAULT_QUALITY,          // 输出质量
            DEFAULT_PITCH | FF_SWISS, // 字体家族和间距
            TEXT("仿宋")          // 字体名称
        );
        // 选择自定义字体到设备上下文
        HFONT hOldFont = (HFONT)SelectObject(hdc_memBuffer, hFont);
        // 设置字体区域
        RECT rect = {
            BUTTON_STARTGAME_X,
            BUTTON_STARTGAME_Y + 250,
            BUTTON_STARTGAME_X + BUTTON_STARTGAME_WIDTH,
            BUTTON_STARTGAME_Y + 300 };
        // 绘制
        DrawText(hdc_memBuffer, TEXT("使用WASD控制方块移动"), -1, &rect, DT_CENTER);
        // 恢复原来的字体
        SelectObject(hdc_memBuffer, hOldFont);
        // 删除自定义字体以释放资源
        DeleteObject(hFont);
    }
    break;
    case STAGE_GAME:
    {
        // 创建一个字体，设置高度为 35（单位是逻辑单元）
        HFONT hFont = CreateFont(
            35,                       // 字体高度
            0,                        // 字体宽度（0 表示自动计算）
            0,                        // 字体的倾斜角度
            0,                        // 字体的基线倾斜角度
            FW_NORMAL,                // 字体的粗细
            FALSE,                    // 是否斜体
            FALSE,                    // 是否下划线
            FALSE,                    // 是否删除线
            DEFAULT_CHARSET,          // 字符集
            OUT_DEFAULT_PRECIS,       // 输出精度
            CLIP_DEFAULT_PRECIS,      // 剪裁精度
            DEFAULT_QUALITY,          // 输出质量
            DEFAULT_PITCH | FF_SWISS, // 字体家族和间距
            TEXT("仿宋")          // 字体名称
        );
        // 选择自定义字体到设备上下文
        HFONT hOldFont = (HFONT)SelectObject(hdc_memBuffer, hFont);
        // 设置字体区域
        RECT rect = {
            BUTTON_SCORE_X + 30,
            BUTTON_SCORE_Y + 50,
            BUTTON_SCORE_X + BUTTON_SCORE_WIDTH - 30,
            BUTTON_SCORE_Y + BUTTON_SCORE_HEIGHT };
        // 绘制
        WCHAR text1[20] = { 0 };
        swprintf(text1, sizeof(text1) / sizeof(text1[0]), L"%.2f\n%d", time_used + (double)((time_end - time_start) / CLOCKS_PER_SEC), score);
        DrawText(hdc_memBuffer, text1, -1, &rect, DT_RIGHT);
        WCHAR text2[20] = { 0 };
        swprintf(text2, sizeof(text2) / sizeof(text2[0]), L"用时\n得分");
        DrawText(hdc_memBuffer, text2, -1, &rect, DT_LEFT);
        // 恢复原来的字体
        SelectObject(hdc_memBuffer, hOldFont);
        // 删除自定义字体以释放资源
        DeleteObject(hFont);

        // 绘制砖块集
        if (brickset != nullptr) {
            SelectObject(hdc_loadBmp, brickset->img);
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    if (brickset->shape[i][j] == 1) {
                        TransparentBlt(
                            hdc_memBuffer, (brickset->cell_x + j) * BRICK_CELL_WIDTH, (brickset->cell_y + i + 4) * BRICK_CELL_HEIGHT,
                            BRICK_CELL_WIDTH, BRICK_CELL_HEIGHT,
                            hdc_loadBmp, 30 * brickset->shape_id, 0, BRICK_CELL_WIDTH, BRICK_CELL_WIDTH,
                            RGB(255, 255, 255));
                    }
                }
            }
        }

        if (pre_brickset != nullptr) {
            SelectObject(hdc_loadBmp, pre_brickset->img);
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    if (pre_brickset->shape[i][j]) {
                        TransparentBlt(
                            hdc_memBuffer, (pre_brickset->cell_x + j) * BRICK_CELL_WIDTH, (pre_brickset->cell_y + i) * BRICK_CELL_HEIGHT,
                            BRICK_CELL_WIDTH, BRICK_CELL_HEIGHT,
                            hdc_loadBmp, 30 * pre_brickset->shape_id, 0, BRICK_CELL_WIDTH, BRICK_CELL_WIDTH,
                            RGB(255, 255, 255));
                    }
                }
            }
        }

        // 绘制base
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                if ((SafeBase(i, j))&&(!blindmode)) {
                    SelectObject(hdc_loadBmp, bmp_Brick);
                    TransparentBlt(
                        hdc_memBuffer, (j + 1) * BRICK_CELL_WIDTH, (i + 5) * BRICK_CELL_HEIGHT,
                        BRICK_CELL_WIDTH, BRICK_CELL_HEIGHT,
                        hdc_loadBmp, 30 * (SafeBase(i, j) - 1), 0, BRICK_CELL_WIDTH, BRICK_CELL_WIDTH,
                        RGB(255, 255, 255));
                }
            }
        }
    }
    break;
    case STAGE_GAME_FOOL:
    {
        // 创建一个字体，设置高度为 35（单位是逻辑单元）
        HFONT hFont = CreateFont(
            35,                       // 字体高度
            0,                        // 字体宽度（0 表示自动计算）
            0,                        // 字体的倾斜角度
            0,                        // 字体的基线倾斜角度
            FW_NORMAL,                // 字体的粗细
            FALSE,                    // 是否斜体
            FALSE,                    // 是否下划线
            FALSE,                    // 是否删除线
            DEFAULT_CHARSET,          // 字符集
            OUT_DEFAULT_PRECIS,       // 输出精度
            CLIP_DEFAULT_PRECIS,      // 剪裁精度
            DEFAULT_QUALITY,          // 输出质量
            DEFAULT_PITCH | FF_SWISS, // 字体家族和间距
            TEXT("仿宋")          // 字体名称
        );
        // 选择自定义字体到设备上下文
        HFONT hOldFont = (HFONT)SelectObject(hdc_memBuffer, hFont);
        // 设置字体区域
        RECT rect1 = {
            BUTTON_SCORE_X + 30,
            BUTTON_SCORE_Y + 50,
            BUTTON_SCORE_X + BUTTON_SCORE_WIDTH - 30,
            BUTTON_SCORE_Y + 500 };
        // 绘制
        WCHAR text[20] = { 0 };
        swprintf(text, sizeof(text) / sizeof(text[0]), L"%.2f\n%d", time_used + (double)((time_end - time_start) / CLOCKS_PER_SEC), score);
        DrawText(hdc_memBuffer, text, -1, &rect1, DT_RIGHT);
        DrawText(hdc_memBuffer, TEXT("用时\n得分"), -1, &rect1, DT_LEFT);
        // 恢复原来的字体
        SelectObject(hdc_memBuffer, hOldFont);
        // 删除自定义字体以释放资源
        DeleteObject(hFont);

        // 创建一个字体，设置高度为 25（单位是逻辑单元）
        HFONT hFont1 = CreateFont(
            25,                       // 字体高度
            0,                        // 字体宽度（0 表示自动计算）
            0,                        // 字体的倾斜角度
            0,                        // 字体的基线倾斜角度
            FW_NORMAL,                // 字体的粗细
            FALSE,                    // 是否斜体
            FALSE,                    // 是否下划线
            FALSE,                    // 是否删除线
            DEFAULT_CHARSET,          // 字符集
            OUT_DEFAULT_PRECIS,       // 输出精度
            CLIP_DEFAULT_PRECIS,      // 剪裁精度
            DEFAULT_QUALITY,          // 输出质量
            DEFAULT_PITCH | FF_SWISS, // 字体家族和间距
            TEXT("仿宋")          // 字体名称
        );
        // 选择自定义字体到设备上下文
        HFONT hOldFont1 = (HFONT)SelectObject(hdc_memBuffer, hFont1);
        // 设置字体区域
        RECT rect2 = {
            BUTTON_SCORE_X + 30,
            BUTTON_SCORE_Y + 260,
            BUTTON_SCORE_X + BUTTON_SCORE_WIDTH - 20,
            BUTTON_SCORE_Y + 500 };
        // 绘制
        DrawText(hdc_memBuffer, TEXT("\
\"J\"键召唤\n删除行方块，200分\n\n\
\"K\"键召唤\n删除列方块，300分\n\n\
\"L\"键召唤\n范围删除方块，500分\n\n"), -1, &rect2, DT_LEFT);
        // 恢复原来的字体
        SelectObject(hdc_memBuffer, hOldFont1);
        // 删除自定义字体以释放资源
        DeleteObject(hFont1);


        // 绘制小道具
        if (gadget != nullptr) {
            SelectObject(hdc_loadBmp, gadget->img);
            TransparentBlt(
                hdc_memBuffer, gadget->cell_x* BRICK_CELL_WIDTH, (gadget->cell_y + 4)* BRICK_CELL_HEIGHT,
                BRICK_CELL_WIDTH, BRICK_CELL_HEIGHT,
                hdc_loadBmp, 30 * gadget->id, 0, BRICK_CELL_WIDTH, BRICK_CELL_WIDTH,
                RGB(255, 255, 255));
        }

        // 绘制砖块集
        if (brickset != nullptr) {
            SelectObject(hdc_loadBmp, brickset->img);
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    if (brickset->shape[i][j] == 1) {
                        TransparentBlt(
                            hdc_memBuffer, (brickset->cell_x + j) * BRICK_CELL_WIDTH, (brickset->cell_y + i + 4) * BRICK_CELL_HEIGHT,
                            BRICK_CELL_WIDTH, BRICK_CELL_HEIGHT,
                            hdc_loadBmp, 30 * brickset->shape_id, 0, BRICK_CELL_WIDTH, BRICK_CELL_WIDTH,
                            RGB(255, 255, 255));
                    }
                }
            }
        }

        if (pre_brickset != nullptr) {
            SelectObject(hdc_loadBmp, pre_brickset->img);
            for (int i = 0; i < 4; i++) {
                for (int j = 0; j < 4; j++) {
                    if (pre_brickset->shape[i][j]) {
                        TransparentBlt(
                            hdc_memBuffer, (pre_brickset->cell_x + j) * BRICK_CELL_WIDTH, (pre_brickset->cell_y + i) * BRICK_CELL_HEIGHT,
                            BRICK_CELL_WIDTH, BRICK_CELL_HEIGHT,
                            hdc_loadBmp, 30 * pre_brickset->shape_id, 0, BRICK_CELL_WIDTH, BRICK_CELL_WIDTH,
                            RGB(255, 255, 255));
                    }
                }
            }
        }

        // 绘制base
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                if ((SafeBase(i, j)) && (!blindmode)) {
                    SelectObject(hdc_loadBmp, bmp_Brick);
                    TransparentBlt(
                        hdc_memBuffer, (j + 1) * BRICK_CELL_WIDTH, (i + 5) * BRICK_CELL_HEIGHT,
                        BRICK_CELL_WIDTH, BRICK_CELL_HEIGHT,
                        hdc_loadBmp, 30 * (SafeBase(i, j) - 1), 0, BRICK_CELL_WIDTH, BRICK_CELL_WIDTH,
                        RGB(255, 255, 255));
                }
            }
        }
    }
    break;
    case STAGE_OVER:
        break;
    case STAGE_HELP:
    {        
        // 创建一个字体，设置高度为 80（单位是逻辑单元）
        HFONT hFont1 = CreateFont(
            80,                       // 字体高度
            0,                        // 字体宽度（0 表示自动计算）
            0,                        // 字体的倾斜角度
            0,                        // 字体的基线倾斜角度
            FW_NORMAL,                // 字体的粗细
            FALSE,                    // 是否斜体
            FALSE,                    // 是否下划线
            FALSE,                    // 是否删除线
            DEFAULT_CHARSET,          // 字符集
            OUT_DEFAULT_PRECIS,       // 输出精度
            CLIP_DEFAULT_PRECIS,      // 剪裁精度
            DEFAULT_QUALITY,          // 输出质量
            DEFAULT_PITCH | FF_SWISS, // 字体家族和间距
            TEXT("仿宋")          // 字体名称
        );
        // 选择自定义字体到设备上下文
        HFONT hOldFont1 = (HFONT)SelectObject(hdc_memBuffer, hFont1);
        // 设置字体区域
        RECT rect1 = {
            30,
            20,
            WINDOW_WIDTH - 30,
            WINDOW_HEIGHT - 30 };
        // 绘制
        DrawText(hdc_memBuffer, TEXT("帮助"), -1, &rect1, DT_LEFT);
        // 恢复原来的字体
        SelectObject(hdc_memBuffer, hOldFont1);
        // 删除自定义字体以释放资源
        DeleteObject(hFont1);

        // 创建一个字体，设置高度为 25（单位是逻辑单元）
        HFONT hFont2 = CreateFont(
            25,                       // 字体高度
            0,                        // 字体宽度（0 表示自动计算）
            0,                        // 字体的倾斜角度
            0,                        // 字体的基线倾斜角度
            FW_NORMAL,                // 字体的粗细
            FALSE,                    // 是否斜体
            FALSE,                    // 是否下划线
            FALSE,                    // 是否删除线
            DEFAULT_CHARSET,          // 字符集
            OUT_DEFAULT_PRECIS,       // 输出精度
            CLIP_DEFAULT_PRECIS,      // 剪裁精度
            DEFAULT_QUALITY,          // 输出质量
            DEFAULT_PITCH | FF_SWISS, // 字体家族和间距
            TEXT("仿宋")          // 字体名称
        );
        // 选择自定义字体到设备上下文
        HFONT hOldFont2 = (HFONT)SelectObject(hdc_memBuffer, hFont2);
        // 设置字体区域
        RECT rect2 = {
            30,
            120,
            WINDOW_WIDTH - 30,
            WINDOW_HEIGHT - 30 };
        // 绘制
        DrawText(hdc_memBuffer, TEXT("\
1、按游戏界面的\"开始游戏\"按钮或者F2键来开始游戏,\n\
2、键盘操作：\n\"A\"左移一格；\n\"D\"右移一格；\n\"W\"旋转方块；\n\"S\"方块下移；\n\"Space\"键可以下落到底；\n\"ESC\"键暂停游戏。\n\
3、计分牌显示的内容：\n\
\"得分\"为本局的分数，计分标准为\n\
    下落一个块10分，一次消一行100分、2行200分、\n\
    3行400分、4行800分，幂次递增。\n\
\"用时\"为本局用时"), -1, &rect2, DT_LEFT);
        // 恢复原来的字体
        SelectObject(hdc_memBuffer, hOldFont2);
        // 删除自定义字体以释放资源
        DeleteObject(hFont2);
    }
    break;
    case STAGE_SETTINGS:
    {
        // 创建一个字体，设置高度为 35（单位是逻辑单元）
        HFONT hFont = CreateFont(
            35,                       // 字体高度
            0,                        // 字体宽度（0 表示自动计算）
            0,                        // 字体的倾斜角度
            0,                        // 字体的基线倾斜角度
            FW_NORMAL,                // 字体的粗细
            FALSE,                    // 是否斜体
            FALSE,                    // 是否下划线
            FALSE,                    // 是否删除线
            DEFAULT_CHARSET,          // 字符集
            OUT_DEFAULT_PRECIS,       // 输出精度
            CLIP_DEFAULT_PRECIS,      // 剪裁精度
            DEFAULT_QUALITY,          // 输出质量
            DEFAULT_PITCH | FF_SWISS, // 字体家族和间距
            TEXT("仿宋")          // 字体名称
        );
        // 选择自定义字体到设备上下文
        HFONT hOldFont = (HFONT)SelectObject(hdc_memBuffer, hFont);
        // 设置字体区域
        RECT rect = {
            20,
            45,
            WINDOW_WIDTH - 120,
            WINDOW_HEIGHT - 30 };

        // 绘制音量数字和文字
        WCHAR text1[25] = { 0 };
        swprintf(text1, sizeof(text1) / sizeof(text1[0]), L"\
%d\n\n\n%d\n\n\n\
%d\n\n\n%d\n\n\n\
%d\n\n\n", bgmVolume, effectVolume, single_point, magnify_point, vcount);
        DrawText(hdc_memBuffer, text1, -1, &rect, DT_RIGHT);
        WCHAR text2[200] = { 0 };
        swprintf(text2, sizeof(text2) / sizeof(text2[0]), L"\
设置背景音音量\n\n\n\
设置音效音量\n\n\n\
设置单行消除得分\n\n\n\
设置多行消除倍率\n\n\n\
设置下落速度\n\n\n\
游戏模式：\n\n\n\
    盲打模式      癞子模式\n\n\n");
        DrawText(hdc_memBuffer, text2, -1, &rect, DT_LEFT);
        // 恢复原来的字体
        SelectObject(hdc_memBuffer, hOldFont);
        // 删除自定义字体以释放资源
        DeleteObject(hFont);
    }
    break;

    // TODO：添加多个游戏场景
    default:
        break;
    }

    // 绘制按钮到缓存
    for (int i = 0; i < buttons.size(); i++)
    {
        Button* button = buttons[i];
        // 形状按钮（方向键、加减号）直接用 GDI 绘制，不依赖位图
        if (button->drawType != BUTTON_DRAW_IMAGE) {
            DrawButtonIcon(hdc_memBuffer, button);
            continue;
        }
        SelectObject(hdc_loadBmp, button->img);
        if (button->buttonID == BUTTON_SCORE_ID) {
            TransparentBlt(
                hdc_memBuffer, button->x, button->y,
                button->width, button->height,
                hdc_loadBmp, 0, 0, button->originwidth, button->originheight,
                RGB(0, 0, 0));
        }
        else {
            TransparentBlt(
                hdc_memBuffer, button->x, button->y,
                button->width, button->height,
                hdc_loadBmp, 0, 0, button->originwidth, button->originheight,
                RGB(255, 255, 255));
        }
    }

    // 绘制打勾到缓存
    for (int i = 0; i < ticks.size(); i++)
    {
        Tick* tick = ticks[i];
        SelectObject(hdc_loadBmp, tick->img);
        TransparentBlt(
            hdc_memBuffer, tick->x, tick->y,
            tick->width, tick->height,
            hdc_loadBmp, tick->state * (tick->originwidth / 2), 0, tick->originwidth / 2, tick->originheight,
            RGB(255, 255, 255));
    }

    // 最后将所有的信息绘制到屏幕上
    BitBlt(hdc_window, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, hdc_memBuffer, 0, 0, SRCCOPY);

    // 回收资源所占的内存（非常重要）
    DeleteObject(blankBmp);
    DeleteDC(hdc_loadBmp);
    DeleteDC(hdc_memBuffer);

    // 结束绘制
    EndPaint(hWnd, &ps);
}

// 生成指定纯色的背景位图（统一替代白/蓝/红三个函数）
HBITMAP CreateSolidBackground(HWND hWnd, COLORREF color)
{
    // 此处不在 WM_PAINT 中，用 GetDC/ReleaseDC，不能用 BeginPaint/EndPaint
    HDC hdc_window = GetDC(hWnd);
    HDC hdc_memBuffer = CreateCompatibleDC(hdc_window);

    HBITMAP bmp_output = CreateCompatibleBitmap(hdc_window, WINDOW_WIDTH, WINDOW_HEIGHT);
    HGDIOBJ hOldBmp = SelectObject(hdc_memBuffer, bmp_output);

    // 用纯色画刷填充整张位图
    RECT rect = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    HBRUSH hBrush = CreateSolidBrush(color);
    FillRect(hdc_memBuffer, &rect, hBrush);

    // 回收资源
    DeleteObject(hBrush);
    SelectObject(hdc_memBuffer, hOldBmp);
    DeleteDC(hdc_memBuffer);
    ReleaseDC(hWnd, hdc_window);

    return bmp_output;
}

HBITMAP CreateGameBackground(HWND hWnd)
{
    HDC hdc_window = GetDC(hWnd);
    HDC hdc_memBuffer = CreateCompatibleDC(hdc_window);
    HDC hdc_loadBmp = CreateCompatibleDC(hdc_window);

    HBITMAP bmp_output = CreateCompatibleBitmap(hdc_window, WINDOW_WIDTH, WINDOW_HEIGHT);
    HGDIOBJ hOldMem = SelectObject(hdc_memBuffer, bmp_output);

    // 白底 + 游戏区底色 + 分隔线：直接用画刷填充，无需中间位图
    RECT rectAll = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    HBRUSH brushWhite = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(hdc_memBuffer, &rectAll, brushWhite);
    DeleteObject(brushWhite);

    RECT rectGame = { 0, 0, GAME_WIDTH, GAME_HEIGHT };
    HBRUSH brushGame = CreateSolidBrush(RGB(10, 10, 10));
    FillRect(hdc_memBuffer, &rectGame, brushGame);
    DeleteObject(brushGame);

    RECT rectLine = { 0, 145, GAME_WIDTH, 150 };
    HBRUSH brushLine = CreateSolidBrush(RGB(237, 28, 36));
    FillRect(hdc_memBuffer, &rectLine, brushLine);
    DeleteObject(brushLine);

    // 画四周石头
    SelectObject(hdc_loadBmp, bmp_Rock);
    for (int i = 0; i < BG_ROWS; i++)
    {
        BitBlt(hdc_memBuffer, 0, i * BG_CELL_HEIGHT, BG_CELL_WIDTH, BG_CELL_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);
        BitBlt(hdc_memBuffer, (BRICK_COLUMNS - 1) * BG_CELL_WIDTH, i * BG_CELL_HEIGHT, BG_CELL_WIDTH, BG_CELL_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);
        BitBlt(hdc_memBuffer, (BG_COLUMNS - 1) * BG_CELL_WIDTH, i * BG_CELL_HEIGHT, BG_CELL_WIDTH, BG_CELL_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);
    }
    for (int j = 0; j < BG_COLUMNS; j++)
    {
        BitBlt(hdc_memBuffer, j * BG_CELL_WIDTH, 0, BG_CELL_WIDTH, BG_CELL_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);
        BitBlt(hdc_memBuffer, j * BG_CELL_WIDTH, (BG_ROWS - 1) * BG_CELL_HEIGHT, BG_CELL_WIDTH, BG_CELL_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);
    }
    for (int j = 12; j < BG_COLUMNS; j++)
    {
        BitBlt(hdc_memBuffer, j * BG_CELL_WIDTH, 8 * BG_CELL_HEIGHT, BG_CELL_WIDTH, BG_CELL_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);
        BitBlt(hdc_memBuffer, j * BG_CELL_WIDTH, (BG_ROWS - 9) * BG_CELL_HEIGHT, BG_CELL_WIDTH, BG_CELL_HEIGHT, hdc_loadBmp, 0, 0, SRCCOPY);
    }

    // 回收资源
    SelectObject(hdc_memBuffer, hOldMem);
    DeleteDC(hdc_loadBmp);
    DeleteDC(hdc_memBuffer);
    ReleaseDC(hWnd, hdc_window);

    return bmp_output;
}

#pragma endregion

#pragma region 其他所需函数

int random(int num) {
    return (rand() % num);
}

int power(int n, int t) {
    if (t == 0)return 1;
    int result = 1;
    for (int i = 0; i < t; i++) {
        result *= n;
    }
    return result;
}

#pragma endregion

// 释放程序运行期间申请的堆对象与 GDI 资源
void CleanUp()
{
    StopAudio("mp3_init");
    StopAudio("mp3_proceed");
    StopAudio("effect1");
    StopAudio("effect2");

    if (currentStage != nullptr) {
        delete currentStage;
        currentStage = nullptr;
    }
    for (size_t i = 0; i < buttons.size(); i++) {
        delete buttons[i];
    }
    buttons.clear();
    for (size_t i = 0; i < ticks.size(); i++) {
        delete ticks[i];
    }
    ticks.clear();
    if (brickset != nullptr) {
        delete brickset;
        brickset = nullptr;
    }
    if (pre_brickset != nullptr) {
        delete pre_brickset;
        pre_brickset = nullptr;
    }
    if (brick != nullptr) {
        delete brick;
        brick = nullptr;
    }
    if (gadget != nullptr) {
        delete gadget;
        gadget = nullptr;
    }

    HBITMAP bitmaps[] = {
        bmp_Title, bmp_Help, bmp_Settings, bmp_Save, bmp_Return,
        bmp_SavingButton, bmp_StartButton, bmp_EndButton, bmp_RestartButton,
        bmp_ContinueButton, bmp_Score, bmp_Rock,
        bmp_Brick, bmp_Gadget, bmp_Tick, bmp_WhiteBackground,
        bmp_GameBackground
    };
    for (int i = 0; i < (int)(sizeof(bitmaps) / sizeof(bitmaps[0])); i++) {
        if (bitmaps[i] != nullptr) {
            DeleteObject(bitmaps[i]);
        }
    }

    for (int k = 0; k < 3; k++) {
        if (file[k] != nullptr) {
            fclose(file[k]);
            file[k] = nullptr;
        }
    }
    if (fp != nullptr) {
        fclose(fp);
        fp = nullptr;
    }
}
