/*
*文件作用：设置读写的实现，默认值已经写好，读取/保存文件的部分先占位，以后按 TODO 补。*/
#include <stdio.h>
#include "Settings.h"
#include <string.h>

/*
作用：把所有设置恢复成默认值（音乐开、音量 50，音效开、音量 50）。
用到的函数/数据：参数 settings；写 SettingsData 四个字段
用到的宏/枚举：默认值 音乐开 50、音效开 50
*/
void settings_reset_default(struct SettingsData* settings)
{
    if (settings == NULL)
    {
        return;
    }
    settings->musicOn = 1;
    settings->musicVolume = 50;
    settings->sfxOn = 1;
    settings->sfxVolume = 50;
    return;
}

/*
作用：读取设置文件（现在先用默认值占位，以后补读文件）
用到的参数/数据：参数 settings；读 SettingsData 四个字段
用到的函数/取数接口：settings_reset_default、fopen / fread / fclose (stdio.h)
用到的宏/枚举：SETTINGS_FILE_PATH ("settings.cfg")
TODO: 以后用 fopen/fread 读 settings.cfg，并检查数值范围；读失败就保留默认值并返回 0
*/
int settings_load(struct SettingsData* settings)
{
    if (settings == NULL)
    {
        return 0;
    }
    FILE* fp = NULL;
    if (fopen_s(&fp, SETTINGS_FILE_PATH, "rb") != 0 || fp == NULL)
    {
        settings_reset_default(settings);
        return 0;
    }

    struct SettingsData temp;
    size_t readLen = fread(&temp, sizeof(struct SettingsData), 1, fp);
    fclose(fp);

    if (readLen != 1)
    {
        settings_reset_default(settings);
        return 0;
    }

    if (temp.musicOn < 0 || temp.musicOn > 1 ||temp.sfxOn < 0 || temp.sfxOn > 1 ||
        temp.musicVolume < 0 || temp.musicVolume > 100 ||
        temp.sfxVolume < 0 || temp.sfxVolume > 100)
    {
        settings_reset_default(settings);
        return 0;
    }

    *settings = temp;
    return 1;
}

/*
作用：保存设置到文件（现在还是空，以后补写文件）
用到的参数/数据：参数 settings；读 SettingsData 四个字段
用到的函数/取数接口：fopen / fwrite / fclose (stdio.h)
用到的宏/枚举：SETTINGS_FILE_PATH ("settings.cfg")
TODO: 以后用 fopen/fwrite 把设置写进 settings.cfg；成功返回 1
*/
int settings_save(const struct SettingsData* settings)
{
    if (settings == 0)
    {
        return 0;
    }
    FILE* fp = NULL;
    if (fopen_s(&fp, SETTINGS_FILE_PATH, "wb") != 0 || fp == NULL) {
        return 0;
    }

    size_t writeLen = fwrite(settings, sizeof(struct SettingsData), 1, fp);
    fclose(fp);

    if (writeLen == 1) {
        return 1;
    }
    else {
        return 0;
    }
}
