/**
 * 文件作用：设置读写的实现：默认值已经写好，读取/保存文件的部分先占位，以后按 TODO 补。
 */

#include "Settings.h"

/* 作用：把所有设置恢复成默认值 */
void settings_reset_default(struct SettingsData* settings) {
    if (settings == 0) {
        return;
    }
    settings->musicOn = 1;
    settings->musicVolume = 50;
    settings->sfxOn = 1;
    settings->sfxVolume = 50;
}

/* 作用：读取设置文件（现在先用默认值占位，以后补读文件） */
int settings_load(struct SettingsData* settings) {
    if (settings == 0) {
        return 0;
    }
    settings_reset_default(settings);
    /* TODO: 以后用 fopen/fread 读 settings.cfg，并检查数值范围；读失败就保留默认值并返回 0 */
    return 0;
}

/* 作用：保存设置到文件（现在还是空壳，以后补写文件） */
int settings_save(const struct SettingsData* settings) {
    if (settings == 0) {
        return 0;
    }
    /* TODO: 以后用 fopen/fwrite 把设置写进 settings.cfg；成功返回 1 */
    return 0;
}
