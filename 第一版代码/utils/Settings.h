/**
 * 文件作用：设置读写接口：定义设置结构 SettingsData，以及“恢复默认、读取设置、保存设置”三个函数。
 */

#pragma once

/* 设置文件名：保存在工程根目录，只存设置，不存进度和排行 */
#define SETTINGS_FILE_PATH "settings.cfg"

/* 设置页编辑的数据：只保留音乐和音效 4 项，不做窗口/分辨率/画质/伤害数字/屏幕震动 */
struct SettingsData {
    int musicOn;        /* 音乐开关：1 开，0 关 */
    int musicVolume;    /* 音乐音量：0~100 */
    int sfxOn;          /* 音效开关：1 开，0 关 */
    int sfxVolume;      /* 音效音量：0~100 */
};

/*
    负责人：tutu
    作用：把所有设置恢复成默认值（音乐开、音量 50，音效开、音量 50）。
    怎么用：设置页点“重置默认”时调用，读不到配置文件时也用它。
    参数：settings - 要改的设置数据。
    返回：无。
*/
void settings_reset_default(struct SettingsData* settings);

/*
    负责人：tutu
    作用：从 settings.cfg 读设置。
    怎么用：进设置页时调用；文件不存在或内容不对，就自动用默认值。
    参数：settings - 用来接读出来的设置。
    返回：读到有效设置返回 1；用了默认值返回 0。
*/
int settings_load(struct SettingsData* settings);

/*
    负责人：tutu
    作用：把设置写进 settings.cfg。
    怎么用：改完设置或离开设置页时调用；只存设置，不存游戏进度。
    参数：settings - 要保存的设置。
    返回：保存成功返回 1；失败返回 0。
*/
int settings_save(const struct SettingsData* settings);
