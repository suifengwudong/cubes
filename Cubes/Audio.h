#pragma once

enum class Bgm
{
    Init,
    Proceed,
    Fool,
};

enum class Effect
{
    Clear,
    Drop,
    GadgetRow,
    GadgetColumn,
    GadgetArea,
};

// 打开全部音频文件，程序运行期间不再重复打开
void AudioInit();
void AudioShutdown();

void AudioSetBgmVolume(int volume);
void AudioSetEffectVolume(int volume);

// 停止当前背景音乐并播放指定的一首
void AudioPlayBgm(Bgm bgm);
void AudioStopBgm();

void AudioPlayEffect(Effect effect);
