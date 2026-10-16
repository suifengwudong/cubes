#pragma once

#pragma region 头文件引用

#define _CRT_SECURE_NO_WARNINGS

// 平台版本头文件
#include "targetver.h"

// Windows 头文件
#define WIN32_LEAN_AND_MEAN // 从 Windows 头文件中排除极少使用的内容
#include <windows.h>

// C 运行时头文件
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <time.h>
#include <thread>

// 资源头文件
#include "resource.h"
#pragma comment(lib, "Msimg32.lib") // 解决报错：无法解析的外部符号 __imp_TransparentBlt

// 其他头文件
#include<mmsystem.h>
#pragma comment(lib,"Winmm.lib")

// TODO: 在此处引用程序需要的其他头文件
#include <cmath>
#include <vector>


#pragma endregion

#pragma region 宏定义

// 窗体
#define WINDOW_TITLEBARHEIGHT 32 // 标题栏高度
#define WINDOW_WIDTH 708         // 游戏窗口宽度
#define WINDOW_HEIGHT 810        // 游戏窗口高度
#define GAME_WIDTH 360           // 方块下落区宽度
#define GAME_HEIGHT 780          // 方块下落区高度

// 计时器
#define TIMER_PAINTTIMER 1          // 游戏的默认计时器ID
#define TIMER_PAINTTIMER_ELAPSE 50  // 默认计时器刷新间隔的毫秒数
#define TIMER_GAMETIMER 2           // 游戏的默认计时器ID
#define TIMER_GAMETIMER_ELAPSE 1000 // 默认计时器刷新间隔的毫秒数
#define TIMER_LOCTIMER 3            // 游戏的默认计时器ID
#define TIMER_LOCTIMER_ELAPSE 50    // 默认计时器刷新间隔的毫秒数


// 游戏阶段
#define STAGE_START 0       // 开始画面的ID
#define STAGE_GAME 1        // 游戏场景的ID
#define STAGE_GAME_FOOL 2   // 癞子玩法游戏场景的ID
#define STAGE_OVER 3        // 游戏结束结算的ID
#define STAGE_PAUSE 4       // 游戏暂停界面的ID
#define STAGE_HELP 5        // 游戏帮助页面的ID
#define STAGE_SETTINGS 6    // 游戏设置界面的ID
#define STAGE_SAVINGS 7     // 游戏存档界面的ID

// 背景
#define BG_CELL_WIDTH 30                            // 背景单格宽度
#define BG_CELL_HEIGHT 30                           // 背景单格高度
#define BG_COLUMNS WINDOW_WIDTH / BG_CELL_WIDTH     // 背景沿X方向的单元个数
#define BG_ROWS WINDOW_HEIGHT / BG_CELL_HEIGHT - 1  // 背景沿Y方向的单元个数

// 砖块
#define BRICK_CELL_WIDTH 30                          // 砖块单格宽度
#define BRICK_CELL_HEIGHT 30                         // 砖块单格高度
#define BRICK_COLUMNS GAME_WIDTH / BRICK_CELL_WIDTH  // 砖块沿X方向的单元个数
#define BRICK_ROWS GAME_HEIGHT / BRICK_CELL_HEIGHT   // 砖块沿Y方向的单元个数
#define BRICK_FRAME_SIZE 4                           // 砖块动画帧序列的大小

// 开始游戏按钮
#define BUTTON_STARTGAME_ID 1001                                           // 开始游戏按钮ID
#define BUTTON_STARTGAME_WIDTH 460                                         // 开始游戏按钮宽度
#define BUTTON_STARTGAME_HEIGHT 200                                        // 开始游戏按钮高度
#define BUTTON_STARTGAME_X (WINDOW_WIDTH - BUTTON_STARTGAME_WIDTH) / 2     // 开始游戏按钮X坐标
#define BUTTON_STARTGAME_Y (WINDOW_HEIGHT - BUTTON_STARTGAME_HEIGHT) / 2   // 开始游戏按钮Y坐标

// 结束游戏按钮
#define BUTTON_ENDGAME_ID 1002                                              // 结束游戏按钮ID

// 重新开始游戏按钮
#define BUTTON_RESTARTGAME_ID 1003                                          // 继续游戏按钮ID

// 继续游戏按钮
#define BUTTON_CONTINUEGAME_ID 1004                                         // 继续游戏按钮ID

// 设置按钮
#define BUTTON_SETTINGS_ID  1006                                            // 设置界面按钮ID

// 帮助按钮
#define BUTTON_HELP_ID 1007                                           // 帮助按钮ID
#define BUTTON_HELP_WIDTH 70                                          // 帮助按钮宽度
#define BUTTON_HELP_HEIGHT 70                                         // 帮助按钮高度
#define BUTTON_HELP_X WINDOW_WIDTH - BUTTON_HELP_WIDTH - 30           // 帮助按钮X坐标
#define BUTTON_HELP_Y WINDOW_HEIGHT - BUTTON_HELP_HEIGHT - 35         // 帮助按钮Y坐标

// 存档按钮
#define BUTTON_SAVE_ID 1008                                           // 存档界面按钮ID

// 返回按钮
#define BUTTON_RETURN_ID 1009                                           // 帮助按钮ID
#define BUTTON_RETURN_WIDTH 70                                          // 帮助按钮宽度
#define BUTTON_RETURN_HEIGHT 70                                         // 帮助按钮高度
#define BUTTON_RETURN_X WINDOW_WIDTH - BUTTON_RETURN_WIDTH - 30         // 帮助按钮X坐标
#define BUTTON_RETURN_Y 35                                              // 帮助按钮Y坐标

// 得分按钮
#define BUTTON_SCORE_ID 1010                                           // 得分按钮ID
#define BUTTON_SCORE_WIDTH 300                                         // 得分按钮宽度
#define BUTTON_SCORE_HEIGHT 180                                        // 得分按钮高度
#define BUTTON_SCORE_X 360                                             // 得分按钮X坐标
#define BUTTON_SCORE_Y 30                                              // 得分按钮Y坐标

// 音量
#define VOLUME_VAR 50                                               // 音量改变量
#define VOLUME_INIT 200                                             // 音量初始值

// 游戏状态参数加减按钮
#define BUTTON_BGMPLUS_WIDTH 70                                                  // 游戏音量加号按钮宽度
#define BUTTON_BGMPLUS_HEIGHT 70                                                 // 游戏音量加号按钮高度
#define BUTTON_BGMPLUS_X 330                                                     // 游戏音量加号按钮X坐标
#define BUTTON_BGMPLUS_Y 30                                                      // 游戏音量加号按钮Y坐标

#define BUTTON_BGMPLUS_ID 1011                                                   // 游戏音量加号按钮ID
#define BUTTON_BGMMINUS_ID 1012                                                  // 游戏音量减号按钮ID
#define BUTTON_EFFECTPLUS_ID 1013                                                // 游戏音量加号按钮ID
#define BUTTON_EFFECTMINUS_ID 1014                                               // 游戏音量减号按钮ID
#define BUTTON_SINGPOINTRATEPLUS_ID 1015                                         // 单行消除分数加号按钮ID
#define BUTTON_SINGPOINTRATEMINUS_ID 1016                                        // 单行消除分数减号按钮ID
#define BUTTON_MAGPOINTRATEPLUS_ID 1017                                          // 单行消除分数加号按钮ID
#define BUTTON_MAGPOINTRATEMINUS_ID 1018                                         // 单行消除分数减号按钮ID
#define BUTTON_SPEEDPLUS_ID 1019                                                 // 速度加号按钮ID
#define BUTTON_SPEEDMINUS_ID 1020                                                // 速度减号按钮ID

// 存档编号
#define BUTTON_SAVINGS_WIDTH 230                                            // 存档按钮宽度
#define BUTTON_SAVINGS_HEIGHT 100                                           // 存档按钮高度
#define BUTTON_SAVINGS_X (WINDOW_WIDTH - BUTTON_SAVINGS_WIDTH) / 2          // 存档按钮X坐标
#define BUTTON_SAVINGS_Y (WINDOW_HEIGHT - BUTTON_SAVINGS_HEIGHT) / 2        // 存档按钮Y坐标

#define BUTTON_SAVINGS1_ID 1023                                              // 存档1按钮ID
#define BUTTON_SAVINGS2_ID 1024                                              // 存档2按钮ID
#define BUTTON_SAVINGS3_ID 1025                                              // 存档3按钮ID

// 方向键按钮
#define BUTTON_DOWN_WIDTH 70                                                // 方向下按钮宽度
#define BUTTON_DOWN_HEIGHT 50                                               // 方向下按钮高度
#define BUTTON_DOWN_X 480                                                   // 方向下按钮X坐标
#define BUTTON_DOWN_Y 420                                                   // 方向下按钮Y坐标

#define BUTTON_DOWN_ID 1030                                                 // 方向下按钮ID
#define BUTTON_LEFT_ID 1031                                                 // 方向左按钮ID
#define BUTTON_RIGHT_ID 1032                                                // 方向右按钮ID
#define BUTTON_UP_ID 1033                                                   // 方向上I按钮D

// Ticks
#define BUTTON_TICK_WIDTH 50                                                // 打勾按钮宽度
#define BUTTON_TICK_HEIGHT 50                                               // 打勾按钮高度
#define BUTTON_TICK_X 270                                                  // 打勾按钮X坐标
#define BUTTON_TICK_Y 665                                                   // 打勾按钮Y坐标

#define BUTTON_TICK_BLINDMODE_ID 1035                                       // 打勾按钮盲打模式ID
#define BUTTON_TICK_FOOLMODE_ID 1036                                        // 打勾按钮癞子模式ID

// 道具用分
#define GADGETJUSE 200
#define GADGETKUSE 300
#define GADGETLUSE 500

// 按钮绘制方式
#define BUTTON_DRAW_IMAGE 0 // 使用位图绘制
#define BUTTON_DRAW_UP 1    // 用 GDI 绘制向上箭头
#define BUTTON_DRAW_DOWN 2  // 用 GDI 绘制向下箭头
#define BUTTON_DRAW_LEFT 3  // 用 GDI 绘制向左箭头
#define BUTTON_DRAW_RIGHT 4 // 用 GDI 绘制向右箭头
#define BUTTON_DRAW_PLUS 5  // 用 GDI 绘制加号
#define BUTTON_DRAW_MINUS 6 // 用 GDI 绘制减号

// TODO: 添加游戏需要的更多宏定义

#pragma endregion

#pragma region 结构体声明

// 场景结构体
struct Stage
{
    int stageID; // 场景编号
    HBITMAP bg;  // 背景图片
    bool pause;  // 游戏是否被暂停（计时器是否运行）

    // TODO: 其他需要记录的信息
};

// 按钮结构体
struct Button
{
    int buttonID;       // 按钮编号
    HBITMAP img;        // 图片
    int x;              // 坐标x
    int y;              // 坐标y
    int width;          // 宽度
    int height;         // 高度
    int originwidth;    // 原宽度
    int originheight;   // 原高度
    int drawType;       // 绘制方式（BUTTON_DRAW_*）
};

// 打勾结构体
struct Tick
{
    int tickID;       // 按钮编号
    HBITMAP img;        // 图片
    int x;              // 坐标x
    int y;              // 坐标y
    int width;          // 宽度
    int height;         // 高度
    int originwidth;    // 原宽度
    int originheight;   // 原高度
    bool state;         // 状态
};

// 砖块结构体
struct Brick
{
    HBITMAP img;        // 图片
    int id;             // 编号
    int cell_x;         // 单元坐标x
    int cell_y;         // 单元坐标y
};


// 砖块集结构体
struct BrickSet
{
    HBITMAP img;        // 图片
    int cell_x;         // 单元坐标x
    int cell_y;         // 单元坐标y

    int shape[4][4];    // 形状
    int shape_id;       // 形状ID
    int orient_id;      // 朝向ID

};


// TODO: 添加游戏需要的更多结构体

#pragma endregion

#pragma region 事件处理函数声明

// 初始化游戏窗体函数
void InitGame(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 键盘按下事件处理函数
void KeyDown(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 键盘松开事件处理函数
void KeyUp(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 鼠标移动事件处理函数
void MouseMove(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 鼠标左键按下事件处理函数
void LButtonDown(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 鼠标左键松开事件处理函数
void LButtonUp(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 鼠标右键按下事件处理函数
void RButtonDown(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 鼠标右键松开事件处理函数
void RButtonUp(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 绘图计时器更新
void PaintUpdate(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 事件计时器更新
void GameUpdate(HWND hWnd, WPARAM wParam, LPARAM lParam);

// 事件计时器2更新
void LocUpdate(HWND hWnd, WPARAM wParam, LPARAM lParam);

// TODO: 添加游戏需要的更多处事件理函数

#pragma endregion

#pragma region 其它游戏状态处理函数声明

// 初始化场景函数
void InitStage(HWND hWnd, int stageID);

// 添加按钮函数
Button* CreateButton(int buttonID, HBITMAP img, int x, int y, int width, int height, int originwidth, int originheight);

// 用 GDI 绘制形状按钮（方向键、加减号）
void DrawButtonIcon(HDC hdc, Button* button);

// 添加打勾函数
Tick* CreateTick(int tickID, HBITMAP img, int x, int y, int width, int height, int originwidth, int originheight, bool state);

// 添加砖块函数
Brick* CreateBrick(HBITMAP img, int id, int x, int y);

// 添加砖块集函数
BrickSet* CreateBrickSet(HBITMAP img, int x, int y, int SHAPE_ID, int ORIENT_ID);

// 刷新砖块状态函数
void UpdateGadgetLocation(HWND hWnd);

void UpdateGadget(HWND hWnd);

void UpdateGadgetDown(HWND hWnd);

// 刷新砖块集合状态函数
void UpdateBrickSetLocation(HWND hWnd);

void UpdateBrickSet(HWND hWnd);

void UpdateBrickSetDown(HWND hWnd);

// 创建存档函数
void ExecuteSavings(HWND hWnd, int savingIndex, int mode);

// 异步播放和停止音效
bool PlayAudioAsync(const char* path, const char* alias, int volume, bool repeat = false);
void StopAudio(const char* alias);

// 砖块下落和碰撞检测
bool MoveBrickSetDown(BrickSet* brickset);
bool MoveBrickDown(Brick* brick);

// TODO: 添加游戏需要的更多函数

#pragma endregion

#pragma region 绘图函数声明

// 绘图函数
void Paint(HWND hWnd);

// 创建指定纯色的背景位图
HBITMAP CreateSolidBackground(HWND hWnd, COLORREF color);

// 创建游戏背景资源
HBITMAP CreateGameBackground(HWND hWnd);

// TODO: 添加游戏需要的更多绘图函数

#pragma endregion

#pragma region 音乐函数

inline void SetVolume(int volume, int type) {
    char command[1000] = { 0 };
    switch (type) {
    case 0:
        sprintf_s(command, "setaudio mp3_init volume to %d", volume);
        mciSendStringA(command, NULL, 0, NULL);
        sprintf_s(command, "setaudio mp3_proceed volume to %d", volume);
        mciSendStringA(command, NULL, 0, NULL);
        break;
    case 1:
        sprintf_s(command, "setaudio effect1 volume to %d", volume);
        mciSendStringA(command, NULL, 0, NULL);
        sprintf_s(command, "setaudio effect2 volume to %d", volume);
        mciSendStringA(command, NULL, 0, NULL);
    }
}

#pragma endregion

#pragma region 其他所需函数

// 随机数生成函数声明
int random(int num);

int power(int n, int t);

// 砖块数组的边界安全访问
int& SafeBase(int y, int x);

// 释放程序运行期间申请的资源
void CleanUp();

#pragma endregion
