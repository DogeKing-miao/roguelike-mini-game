/**
 * 文件作用：设置页：用鼠标点击开关和加减按钮修改设置，保存后返回来源页。
 */

#include <stdio.h>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Settings.h"
#include "../../utils/Audio.h"

/* 正在编辑的设置：进页面时读出来，离开时存回去 */
static struct SettingsData settings;

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；读本页 static SettingsData settings
   要用的函数/取数接口：settings_load(&settings)
   用到的宏/枚举：SettingsData
*/
void settings_page_enter(void) {
    settings_load(&settings);
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读/写本页 static settings.musicOn / musicVolume / sfxOn / sfxVolume、runtimeData.settingsOrigin
   要用的函数/取数接口：audio_set_enabled、audio_set_volume、settings_reset_default(&settings)、settings_save(&settings)、view_goto(PAGE_MAIN_MENU / PAGE_PAUSE)、audio_play_sfx、peekmessage、swprintf、EasyX 绘制函数
   用到的宏/枚举：SETTINGS_FILE_PATH、PAGE_MAIN_MENU、PAGE_PAUSE、SettingsData
*/
void settings_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 用 outtextxy 写设置列表，每一项右边画对应的鼠标控件（只有这 4 行，不要做窗口模式、分辨率、画质、伤害数字、屏幕震动）：
       音乐开关/音量、音效开关/音量；底部画「重置默认」「返回」按钮。
    2. 鼠标左键点击控件：
       - 开关按钮：在 0/1 之间切换，改完立刻调 audio_set_enabled(settings.musicOn, settings.sfxOn)；
       - 音量「-」「+」按钮：每次减 10 / 加 10，限制在 0~100，改完立刻调 audio_set_volume(settings.musicVolume, settings.sfxVolume)。
    3. 鼠标左键点「重置默认」→ settings_reset_default(&settings)，并同步调 audio_set_enabled 和 audio_set_volume。
    4. 鼠标左键点「返回」→ 先 settings_save(&settings)，再按 runtimeData.settingsOrigin 跳回：
       0 → PAGE_MAIN_MENU；1 → PAGE_PAUSE。
    */
}