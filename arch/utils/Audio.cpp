/**
 * 文件作用：声音工具的占位实现：函数先留空，以后再补真正的播放代码。
 */

#include <windows.h>
#include <mmsystem.h>
#include <string.h>
#include "Audio.h"

/* 作用：初始化声音系统（现在还是空壳） */
/* 用到的参数/数据：无参数；初始化模块内 static 开关、音量、路径和播放状态
   要用的函数/取数接口：audio_stop_music（清理时可选）
*/
void audio_init(void) {
    /* TODO: 以后初始化声音播放 */
}

/* 作用：停止所有声音并释放资源（现在还是空壳） */
/* 用到的参数/数据：无参数；清理模块内 static 播放状态
   要用的函数/取数接口：audio_stop_music、mciSendStringA / PlaySoundA
*/
void audio_shutdown(void) {
    /* TODO: 以后停止播放并释放资源 */
}

/* 作用：播放一次短音效（现在还是空壳） */
/* 用到的参数/数据：参数 fileName（如 "res/sounds/click.wav"）；读取 static sfxOn / sfxVolume
   要用的函数/取数接口：GetFileAttributesA（检查文件）、PlaySoundA 或 mciSendStringA
   用到的宏/枚举：res/sounds/ 相对路径约定
*/
void audio_play_sfx(const char* fileName) {
    /* TODO: 以后播放 wav 音效，并看 sfxOn / sfxVolume */
    (void)fileName;
}

/* 作用：循环播放背景音乐（现在还是空壳） */
/* 用到的参数/数据：参数 fileName；读取 static musicOn / musicVolume / 当前音乐路径
   要用的函数/取数接口：audio_stop_music、GetFileAttributesA、mciSendStringA / PlaySoundA
   用到的宏/枚举：res/sounds/ 相对路径约定
*/
void audio_play_music(const char* fileName) {
    /* TODO: 以后循环播放背景音乐，并看 musicOn / musicVolume */
    (void)fileName;
}

/* 作用：停止背景音乐（现在还是空壳） */
/* 用到的参数/数据：无参数；读取 static g_musicOpened / g_musicPlaying
   要用的函数/取数接口：mciSendStringA（stop/close 当前 alias）
*/
void audio_stop_music(void) {
    /* TODO: 以后停止背景音乐 */
}

/* 作用：保存并应用音量（现在还是空壳） */
/* 用到的参数/数据：参数 musicVolume、sfxVolume；保存到模块内 static 音量（限制 0~100）
   要用的函数/取数接口：mciSendStringA（正在播放时设置音量）
*/
void audio_set_volume(int musicVolume, int sfxVolume) {
    /* TODO: 在模块内 static 变量保存音量（0~100），并应用到正在播放的音乐/音效 */
    (void)musicVolume;
    (void)sfxVolume;
}

/* 作用：保存并应用音乐和音效开关（现在还是空壳） */
/* 用到的参数/数据：参数 musicOn、sfxOn；保存到模块内 static 开关
   要用的函数/取数接口：audio_stop_music（关音乐时）
*/
void audio_set_enabled(int musicOn, int sfxOn) {
    /* TODO: 在模块内 static 变量保存 musicOn / sfxOn，关掉音乐时立即停止当前背景音乐，播放前也检查这两个开关 */
    (void)musicOn;
    (void)sfxOn;
}
