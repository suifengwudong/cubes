#include "SaveStore.h"

#include <algorithm>
#include <cstdio>

namespace
{
constexpr int MAX_BRICK_VALUE = 7;
constexpr int MIN_TIME_USED = 0;

std::filesystem::path SavePath(int slot)
{
    return ExecutableDirectory() / "sav" / ("saving" + std::to_string(slot + 1) + ".txt");
}

bool SlotValid(int slot)
{
    return slot >= 0 && slot < SAVE_SLOT_COUNT;
}

void Clamp(SaveData& data)
{
    for (int row = 0; row < BOARD_ROWS; ++row)
        for (int column = 0; column < BOARD_COLUMNS; ++column)
            data.cells[row][column] = std::clamp(data.cells[row][column], 0, MAX_BRICK_VALUE);

    data.score = std::max(data.score, 0);
    data.timeUsed = std::max(data.timeUsed, static_cast<double>(MIN_TIME_USED));
    data.bgmVolume = std::clamp(data.bgmVolume, 0, VOLUME_MAX);
    data.effectVolume = std::clamp(data.effectVolume, 0, VOLUME_MAX);
    data.speed = std::clamp(data.speed, SPEED_MIN, SPEED_MAX);
}
}

void EnsureSaveDirectory()
{
    CreateDirectoryW((ExecutableDirectory() / "sav").c_str(), nullptr);
}

bool LoadSave(int slot, SaveData& data)
{
    if (!SlotValid(slot))
        return false;

    FILE* file = _wfopen(SavePath(slot).c_str(), L"r");
    if (file == nullptr)
        return false;

    bool complete = true;

    // 当前格式以注释行开头，旧格式直接是数据
    const int firstCharacter = fgetc(file);
    if (firstCharacter == '#')
    {
        char line[64];
        if (fgets(line, sizeof(line), file) == nullptr)
            complete = false;
    }
    else if (firstCharacter != EOF)
    {
        ungetc(firstCharacter, file);
    }
    else
    {
        complete = false;
    }

    for (int row = 0; complete && row < BOARD_ROWS; ++row)
    {
        for (int column = 0; column < BOARD_COLUMNS; ++column)
        {
            if (fscanf(file, "%d", &data.cells[row][column]) != 1)
            {
                complete = false;
                break;
            }
        }
    }

    if (complete)
    {
        if (fscanf(file, "%d %lf %d %d %d", &data.score, &data.timeUsed, &data.bgmVolume,
                   &data.effectVolume, &data.speed) != 5)
            complete = false;
    }

    fclose(file);

    if (complete)
        Clamp(data);
    return complete;
}

bool WriteSave(int slot, const SaveData& data)
{
    if (!SlotValid(slot))
        return false;

    FILE* file = _wfopen(SavePath(slot).c_str(), L"w");
    if (file == nullptr)
        return false;

    fprintf(file, "# cubes-save v1\n");
    for (int row = 0; row < BOARD_ROWS; ++row)
    {
        for (int column = 0; column < BOARD_COLUMNS; ++column)
            fprintf(file, "%d ", data.cells[row][column]);
        fprintf(file, "\n");
    }
    fprintf(file, "%d %.2f %d %d %d\n", data.score, data.timeUsed, data.bgmVolume,
            data.effectVolume, data.speed);

    return fclose(file) == 0;
}

void ResetSave(int slot)
{
    if (!SlotValid(slot))
        return;
    WriteSave(slot, SaveData{});
}
