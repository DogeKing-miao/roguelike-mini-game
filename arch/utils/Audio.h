/**
 * 文件作用：声音工具接口：初始化/关闭声音、播放音效、播放/停止音乐、设置音量。
 */

#pragma once

/*
    负责人：
    作用：初始化声音系统。
    怎么用：程序启动时调用一次；以后可以用 PlaySound 或 mciSendString 实现。
    参数：无。
    返回：无。
*/
void audio_init(void);

/*
    负责人：
    作用：停止所有声音并关闭声音系统。
    怎么用：退出游戏时调用。
    参数：无。
    返回：无。
*/
void audio_shutdown(void);

/*
    负责人：
    作用：播放一次短音效（wav 文件）。
    怎么用：受音效开关和音效音量控制；文件不存在或关了就忽略。
    参数：fileName - 音效文件路径，比如 "res/sounds/click.wav"。
    返回：无。
*/
void audio_play_sfx(const char* fileName);

/*
    负责人：
    作用：循环播放背景音乐。
    怎么用：受音乐开关和音量控制；本来在放音乐就换成新的。
    参数：fileName - 音乐文件路径。
    返回：无。
*/
void audio_play_music(const char* fileName);

/*
    负责人：
    作用：停止背景音乐。
    参数：无。
    返回：无。
*/
void audio_stop_music(void);

/*
    负责人：
    作用：设置音乐和音效的音量。
    怎么用：音量传 0~100，超范围会自动截到 0 或 100。
    参数：musicVolume - 音乐音量；sfxVolume - 音效音量。
    返回：无。
*/
void audio_set_volume(int musicVolume, int sfxVolume);

/*
    负责人：
    作用：设置音乐和音效的开关状态。
    怎么用：启动读取 settings.cfg 后、设置页切换开关或重置默认时调用。
    参数：musicOn - 音乐开关（1 开 0 关）；sfxOn - 音效开关（1 开 0 关）。
    返回：无。
*/
void audio_set_enabled(int musicOn, int sfxOn);
