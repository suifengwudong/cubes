#include "Audio.h"

#include "Config.h"

#include <mmsystem.h>

#include <filesystem>

#pragma comment(lib, "Winmm.lib")

namespace
{
struct Sound
{
    const wchar_t* alias;
    const char* relativePath;
    bool background;
    bool opened;
};

Sound sounds[] =
{
    { L"bgm_init",      "res/mp3/Game_init_bgm.mp3",       true,  false },
    { L"bgm_proceed",   "res/mp3/Game_proceed_bgm.mp3",    true,  false },
    { L"bgm_fool",      "res/mp3/Game_foolmode_bgm.mp3",   true,  false },
    { L"effect_clear",  "res/mp3/Effect_eluminatingRaw.mp3", false, false },
    { L"effect_drop",   "res/mp3/Effect_moveCube.mp3",     false, false },
    { L"effect_row",    "res/mp3/Effect_J.mp3",            false, false },
    { L"effect_column", "res/mp3/Effect_K.mp3",            false, false },
    { L"effect_area",   "res/mp3/Effect_L.mp3",            false, false },
};

int bgmVolume = VOLUME_INIT;
int effectVolume = VOLUME_INIT;

bool Send(const std::wstring& command)
{
    return mciSendStringW(command.c_str(), nullptr, 0, nullptr) == 0;
}

void ApplyVolume(Sound& sound)
{
    Send(std::wstring(L"setaudio ") + sound.alias + L" volume to " +
         std::to_wstring(sound.background ? bgmVolume : effectVolume));
}

const wchar_t* AliasOf(Bgm bgm)
{
    switch (bgm)
    {
    case Bgm::Init:
        return L"bgm_init";
    case Bgm::Proceed:
        return L"bgm_proceed";
    case Bgm::Fool:
        return L"bgm_fool";
    }
    return L"bgm_init";
}

const wchar_t* AliasOf(Effect effect)
{
    switch (effect)
    {
    case Effect::Clear:
        return L"effect_clear";
    case Effect::Drop:
        return L"effect_drop";
    case Effect::GadgetRow:
        return L"effect_row";
    case Effect::GadgetColumn:
        return L"effect_column";
    case Effect::GadgetArea:
        return L"effect_area";
    }
    return L"effect_clear";
}

Sound* FindSound(const wchar_t* alias)
{
    for (Sound& sound : sounds)
    {
        if (std::wstring(sound.alias) == alias)
            return &sound;
    }
    return nullptr;
}
}

void AudioInit()
{
    for (Sound& sound : sounds)
    {
        std::error_code error;
        const std::filesystem::path fullPath = ExecutableDirectory() / sound.relativePath;
        if (!std::filesystem::exists(fullPath, error))
        {
            sound.opened = false;
            continue;
        }

        sound.opened = Send(L"open \"" + fullPath.wstring() + L"\" type mpegvideo alias " + sound.alias);
        if (sound.opened)
            ApplyVolume(sound);
    }
}

void AudioShutdown()
{
    for (Sound& sound : sounds)
    {
        if (sound.opened)
        {
            Send(std::wstring(L"close ") + sound.alias);
            sound.opened = false;
        }
    }
}

void AudioSetBgmVolume(int volume)
{
    bgmVolume = volume;
    for (Sound& sound : sounds)
    {
        if (sound.background && sound.opened)
            ApplyVolume(sound);
    }
}

void AudioSetEffectVolume(int volume)
{
    effectVolume = volume;
    for (Sound& sound : sounds)
    {
        if (!sound.background && sound.opened)
            ApplyVolume(sound);
    }
}

void AudioPlayBgm(Bgm bgm)
{
    AudioStopBgm();

    Sound* sound = FindSound(AliasOf(bgm));
    if (sound == nullptr || !sound->opened)
        return;

    ApplyVolume(*sound);
    Send(std::wstring(L"play ") + sound->alias + L" from 0 repeat");
}

void AudioStopBgm()
{
    for (Sound& sound : sounds)
    {
        if (sound.background && sound.opened)
            Send(std::wstring(L"stop ") + sound.alias);
    }
}

void AudioPlayEffect(Effect effect)
{
    Sound* sound = FindSound(AliasOf(effect));
    if (sound == nullptr || !sound->opened)
        return;

    ApplyVolume(*sound);
    Send(std::wstring(L"play ") + sound->alias + L" from 0");
}
