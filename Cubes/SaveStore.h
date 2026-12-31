#pragma once

#include "Board.h"

struct SaveData
{
    int cells[BOARD_ROWS][BOARD_COLUMNS] = {};
    int score = 0;
    double timeUsed = 0.0;
    int bgmVolume = VOLUME_INIT;
    int effectVolume = VOLUME_INIT;
    int speed = SPEED_INIT;
};

// 建立存档目录，程序启动时调用一次
void EnsureSaveDirectory();

// 读取存档位，文件不存在或内容不完整时返回 false
bool LoadSave(int slot, SaveData& data);

// 写出存档位，写入失败时返回 false
bool WriteSave(int slot, const SaveData& data);

// 把存档位重置为初始状态
void ResetSave(int slot);
