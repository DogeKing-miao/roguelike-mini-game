/**
 * 文件作用：播放短音效和循环背景音乐，管理各自的音量和开关。
 */
#define _SILENCE_EXPERIMENTAL_COROUTINE_DEPRECATION_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>
#include <roapi.h>
#include <shcore.h>
#include <shlwapi.h>
#include <algorithm>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Windows.Media.Playback.h>
#include <winrt/Windows.Storage.Streams.h>
#include "Audio.h"

#pragma comment(lib, "windowsapp.lib")
#pragma comment(lib, "shcore.lib")
#pragma comment(lib, "shlwapi.lib")

using winrt::Windows::Media::Core::MediaSource;
using winrt::Windows::Media::Playback::MediaPlayer;
using winrt::Windows::Storage::Streams::IRandomAccessStream;

static MediaPlayer g_musicPlayer{ nullptr };
static MediaPlayer g_sfxPlayer{ nullptr };

static bool g_audioReady = false;
static bool g_ownsApartment = false;
static bool g_musicOn = true;
static bool g_sfxOn = true;

static int g_musicVolume = 50;
static int g_sfxVolume = 50;

/* 关闭播放器并释放它持有的资源 */
static void close_player(MediaPlayer& player) {
    if (!player) {
        return;
    }

    try {
        player.Close();
    }
    catch (const winrt::hresult_error&) {
        /* 播放器不可用时，仍继续释放引用 */
    }

    player = nullptr;
}

/* 把保存的音量应用到播放器 */
static void apply_volume(const MediaPlayer& player, int volume) {
    if (!player) {
        return;
    }

    try {
        player.Volume(volume / 100.0);
    }
    catch (const winrt::hresult_error&) {
        /* 播放器暂不可用时，保留音量设置供下次播放使用 */
    }
}

/* 打开并播放一个音频文件 */
static void play_file(
    MediaPlayer& player,
    const char* fileName,
    int volume,
    bool loop
) {
    if (fileName == nullptr || fileName[0] == '\0') {
        return;
    }

    audio_init();

    if (!g_audioReady) {
        return;
    }

    try {
        const auto path = winrt::to_hstring(fileName);
        const wchar_t* extension = PathFindExtensionW(path.c_str());
        const wchar_t* contentType = nullptr;

        if (lstrcmpiW(extension, L".wav") == 0) {
            contentType = L"audio/wav";
        }
        else if (lstrcmpiW(extension, L".mp3") == 0) {
            contentType = L"audio/mpeg";
        }
        else {
            return;
        }

        winrt::com_ptr<IStream> file;

        const HRESULT openResult = SHCreateStreamOnFileEx(
            path.c_str(),
            STGM_READ | STGM_SHARE_DENY_WRITE,
            0,
            FALSE,
            nullptr,
            file.put()
        );
        if (FAILED(openResult)) {
            OutputDebugStringW(L"[Audio] Cannot open audio file.\n");
            return;
        }

        IRandomAccessStream stream{ nullptr };

        const HRESULT streamResult = CreateRandomAccessStreamOverStream(
            file.get(),
            BSOS_DEFAULT,
            winrt::guid_of<IRandomAccessStream>(),
            winrt::put_abi(stream)
        );
        if (FAILED(streamResult)) {
            OutputDebugStringW(L"[Audio] Cannot create audio stream.\n");
            return;
        }

        const auto source = MediaSource::CreateFromStream(stream, contentType);

        if (!player) {
            player = MediaPlayer{};
        }

        player.Volume(volume / 100.0);
        player.IsLoopingEnabled(loop);
        player.Source(source);
        player.Play();
    }
    catch (const winrt::hresult_error&) {
        /* 文件找不到或无法播放时，忽略本次播放 */
    }
}

/* 初始化声音系统 */
void audio_init(void) {
    if (g_audioReady) {
        return;
    }

    const HRESULT result = RoInitialize(RO_INIT_MULTITHREADED);

    if (SUCCEEDED(result)) {
        g_ownsApartment = true;
        g_audioReady = true;
    }
    else if (result == RPC_E_CHANGED_MODE) {
        /* 当前线程已由其他模块初始化 COM，沿用它的环境 */
        g_ownsApartment = false;
        g_audioReady = true;
    }
}

/* 停止播放并释放声音资源 */
void audio_shutdown(void) {
    audio_stop_music();
    close_player(g_sfxPlayer);

    if (g_ownsApartment) {
        RoUninitialize();
    }

    g_ownsApartment = false;
    g_audioReady = false;
}

/* 播放一次短音效 */
void audio_play_sfx(const char* fileName) {
    if (!g_sfxOn) {
        return;
    }

    play_file(g_sfxPlayer, fileName, g_sfxVolume, false);
}

/* 循环播放背景音乐 */
void audio_play_music(const char* fileName) {
    if (!g_musicOn) {
        return;
    }

    play_file(g_musicPlayer, fileName, g_musicVolume, true);
}

/* 停止背景音乐 */
void audio_stop_music(void) {
    close_player(g_musicPlayer);
}

/* 设置音乐和音效音量 */
void audio_set_volume(int musicVolume, int sfxVolume) {
    g_musicVolume = std::clamp(musicVolume, 0, 100);
    g_sfxVolume = std::clamp(sfxVolume, 0, 100);

    apply_volume(g_musicPlayer, g_musicVolume);
    apply_volume(g_sfxPlayer, g_sfxVolume);
}

/* 设置音乐和音效开关 */
void audio_set_enabled(int musicOn, int sfxOn) {
    g_musicOn = (musicOn != 0);
    g_sfxOn = (sfxOn != 0);

    if (!g_musicOn) {
        audio_stop_music();
    }

    if (!g_sfxOn) {
        close_player(g_sfxPlayer);
    }
}