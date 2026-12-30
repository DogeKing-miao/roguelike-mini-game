/**
 * 文件作用：剧情页：纯文字剧情，背景 + 逐行累积的文字；一行显示完后停顿约 700ms 自动接下一行。
 *
 * 操作：
 *   鼠标左键点击任意处 / 空格：当前行未显示完则补全；显示完则立刻进入下一行。
 *   Enter：跳过整段剧情（调用 flow_story_skip）。
 *   Esc：本页不做全局返回（剧情由流程控制）。
 *
 * 说明：
 *   1. 本页按当前 UI 方向只画背景和文字，不画对话框、头像、标题、按钮或提示；
 *      当前不加载任何图片素材，背景用深色渐变代替，后续接入素材时只替换背景绘制。
 *   2. 打字机和逐行节奏由本页负责推进（charIndex / charTimerMs）；
 *      flow_story_next / flow_story_skip 负责句数推进、finished 标记和阶段切换。
 *      flow_update 不需要再重复推进剧情打字机，否则一次点击会跳两格。
 */

#include <windows.h>
#include <cwchar>
#include <string>
#include <vector>
#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"

namespace {

const COLORREF STORY_BG_TOP = RGB(4, 10, 20);
const COLORREF STORY_BG_BOTTOM = RGB(15, 34, 56);
const COLORREF STORY_TEXT = RGB(238, 243, 250);
const COLORREF STORY_TEXT_SHADOW = RGB(2, 6, 12);

const int STORY_TEXT_X = 96;
const int STORY_TEXT_TOP = 44;
const int STORY_FONT_SIZE = 30;
const int STORY_LINE_HEIGHT = 64;
const int STORY_TEXT_MAX_WIDTH = 1088;
const int STORY_TYPE_MS = 32;       /* 每个字 32ms */
const int STORY_LINE_HOLD_MS = 700; /* 一行显示完后停顿 700ms 再自动下一行 */

/* 本页动画状态（不放进 GameState；换页/重置时清零） */
int g_holdTimerMs = 0;
int g_lastStoryId = -1;
int g_lastLineIndex = -1;

void story_set_font(int size, bool bold) {
    settextstyle(size, 0, L"微软雅黑", 0, 0, bold ? FW_BOLD : FW_NORMAL, false, false, false);
    setbkmode(TRANSPARENT);
}

std::wstring story_wide(const char* src) {
    if (src == NULL || src[0] == '\0') {
        return std::wstring();
    }
    int len = MultiByteToWideChar(CP_UTF8, 0, src, -1, NULL, 0);
    if (len <= 1) {
        return std::wstring();
    }
    std::wstring out((size_t)(len - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, src, -1, &out[0], len);
    return out;
}

int story_story_id(const struct StoryState* story) {
    if (story->storyId < STORY_ID_OPENING || story->storyId > STORY_ID_DEFEAT) {
        return STORY_ID_OPENING;
    }
    return story->storyId;
}

bool story_is_closing_punctuation(wchar_t ch) {
    static const wchar_t kClosing[] = L"，。！？：；、）》】”’…—";
    return wcschr(kClosing, ch) != NULL;
}

/* 按像素宽度折行；调用前先设置好字体。 */
std::vector<std::wstring> story_wrap(const std::wstring& text, int maxWidth) {
    std::vector<std::wstring> lines;
    std::wstring current;
    for (size_t i = 0; i < text.size(); i++) {
        wchar_t ch = text[i];
        if (ch == L'\n') {
            lines.push_back(current);
            current.clear();
            continue;
        }
        current.push_back(ch);
        if (current.size() > 1 && textwidth(current.c_str()) > maxWidth) {
            if (story_is_closing_punctuation(ch) && current.size() >= 2) {
                wchar_t previous = current[current.size() - 2];
                current.resize(current.size() - 2);
                if (!current.empty()) {
                    lines.push_back(current);
                }
                current.clear();
                current.push_back(previous);
                current.push_back(ch);
            } else {
                current.pop_back();
                if (!current.empty()) {
                    lines.push_back(current);
                }
                current.clear();
                current.push_back(ch);
            }
        }
    }
    if (!current.empty() || lines.empty()) {
        lines.push_back(current);
    }
    return lines;
}

void draw_story_background(void) {
    for (int y = 0; y < WINDOW_HEIGHT; y += 8) {
        float t = (float)y / (float)(WINDOW_HEIGHT - 1);
        int r = (int)(4 + (15 - 4) * t);
        int g = (int)(10 + (34 - 10) * t);
        int b = (int)(20 + (56 - 20) * t);
        setfillcolor(RGB(r, g, b));
        solidrectangle(0, y, WINDOW_WIDTH, y + 8);
    }

}

void story_reset_animation(void) {
    g_holdTimerMs = 0;
    g_lastStoryId = -1;
    g_lastLineIndex = -1;
}

void story_route_when_finished(void) {
    struct GameState* state = &runtimeData.game;
    int storyId = story_story_id(&state->story);

    if (storyId == STORY_ID_OPENING) {
        if (state->phase == PHASE_TUTORIAL) {
            view_goto(PAGE_TUTORIAL);
        } else if (state->phase == PHASE_BATTLE) {
            view_goto(PAGE_BATTLE);
        }
    } else if (storyId == STORY_ID_VICTORY) {
        view_goto(PAGE_VICTORY);
    } else if (storyId == STORY_ID_DEFEAT) {
        view_goto(PAGE_DEFEAT);
    }
}

/* 把当前这一句转成宽字符；调用者负责 clamp。 */
std::wstring story_line_text(int storyId, int lineIndex) {
    const struct StoryLineDef* line = data_get_story_line(storyId, lineIndex);
    if (line == NULL) {
        return std::wstring();
    }
    return story_wide(line->text);
}

void story_draw_lines(const struct StoryState* story) {
    int storyId = story_story_id(story);
    int count = data_story_count(storyId);
    if (count <= 0) {
        return;
    }
    int lineIndex = story->lineIndex;
    if (lineIndex < 0) {
        lineIndex = 0;
    }
    if (lineIndex >= count) {
        lineIndex = count - 1;
    }

    story_set_font(STORY_FONT_SIZE, false);
    int y = STORY_TEXT_TOP;
    for (int i = 0; i <= lineIndex; i++) {
        std::wstring full = story_line_text(storyId, i);
        int len = (int)full.size();
        int visible = (i == lineIndex) ? story->charIndex : len;
        if (visible < 0) {
            visible = 0;
        }
        if (visible > len) {
            visible = len;
        }

        std::vector<std::wstring> rows = story_wrap(full, STORY_TEXT_MAX_WIDTH);
        int remaining = visible;
        for (size_t row = 0; row < rows.size(); row++) {
            if (y >= WINDOW_HEIGHT) {
                break;
            }
            std::wstring part;
            if (remaining > 0) {
                int take = remaining < (int)rows[row].size() ? remaining : (int)rows[row].size();
                part = rows[row].substr(0, (size_t)take);
                remaining -= take;
            }
            if (!part.empty()) {
                settextcolor(STORY_TEXT_SHADOW);
                outtextxy(STORY_TEXT_X + 3, y + 3, part.c_str());
                settextcolor(STORY_TEXT);
                outtextxy(STORY_TEXT_X, y, part.c_str());
            }
            y += STORY_LINE_HEIGHT;
        }
    }
}

}  /* namespace */

/* 作用：刚进入本页时调用一次，重置本页动画；剧情进度沿用 story_page_set_id 写入的数据 */
void story_page_enter(void) {
    story_reset_animation();
}

/*
    作用：记下这次要播哪段剧情，并把句数、字数、打字机计时、finished 重置到第一句开头。
    说明：剧情编号范围为 STORY_ID_OPENING ~ STORY_ID_DEFEAT；非法编号回退到开场。
*/
void story_page_set_id(int storyId) {
    struct StoryState* story = &runtimeData.game.story;
    if (storyId < STORY_ID_OPENING || storyId > STORY_ID_DEFEAT) {
        storyId = STORY_ID_OPENING;
    }
    story->storyId = storyId;
    story->lineIndex = 0;
    story->charIndex = 0;
    story->charTimerMs = 0;
    story->finished = 0;
    story_reset_animation();
}

/* 作用：每帧推进剧情文字、处理点击/空格/Enter，并画纯文字剧情页 */
void story_page_draw(int dlt) {
    if (dlt < 0) {
        dlt = 0;
    }

    struct GameState* state = &runtimeData.game;
    struct StoryState* story = &state->story;
    int storyId = story_story_id(story);
    int count = data_story_count(storyId);

    /* 读取本帧输入；剧情页没有可见按钮：点击/空格补全或下一句，Enter 跳过整段 */
    bool clicked = false;
    bool space = false;
    bool enter = false;
    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE | EX_KEY)) {
        if (msg.message == WM_LBUTTONDOWN) {
            clicked = true;
        } else if (msg.message == WM_KEYDOWN) {
            if (msg.vkcode == VK_SPACE) {
                space = true;
            } else if (msg.vkcode == VK_RETURN) {
                enter = true;
            }
        }
    }

    if (count <= 0) {
        /* 数据没有配置时直接当作看完，交给流程/路由处理 */
        if (!story->finished) {
            story->finished = 1;
            story->lineIndex = 0;
            story->charIndex = 0;
        }
    } else {
        int lineIndex = story->lineIndex;
        if (lineIndex < 0) {
            lineIndex = 0;
            story->lineIndex = 0;
        }
        if (lineIndex >= count) {
            lineIndex = count - 1;
            story->lineIndex = lineIndex;
        }

        /* 换行/换段时清空行末停顿计时 */
        if (storyId != g_lastStoryId || lineIndex != g_lastLineIndex) {
            g_holdTimerMs = 0;
            g_lastStoryId = storyId;
            g_lastLineIndex = lineIndex;
        }

        if (!story->finished) {
            std::wstring full = story_line_text(storyId, lineIndex);
            int len = (int)full.size();
            if (story->charIndex < 0) {
                story->charIndex = 0;
            }
            if (story->charIndex > len) {
                story->charIndex = len;
            }

            if (enter) {
                /* 架构约定：Enter 跳过整段剧情 */
                flow_story_skip();
                g_holdTimerMs = 0;
            } else if (clicked || space) {
                if (story->charIndex < len) {
                    /* 当前行没打完：先补全 */
                    story->charIndex = len;
                    story->charTimerMs = 0;
                } else {
                    /* 当前行已打完：立刻进入下一句（由流程推进） */
                    flow_story_next();
                }
                g_holdTimerMs = 0;
            }

            if (!story->finished && count > 0) {
                /* 重新读当前行，避免上面 flow_story_next() 已经换了行 */
                lineIndex = story->lineIndex;
                if (lineIndex < 0) {
                    lineIndex = 0;
                }
                if (lineIndex >= count) {
                    lineIndex = count - 1;
                }
                full = story_line_text(storyId, lineIndex);
                len = (int)full.size();

                if (story->charIndex < len) {
                    /* 本页负责逐字打字机；每 32ms 显示一个字 */
                    story->charTimerMs += dlt;
                    while (story->charTimerMs >= STORY_TYPE_MS && story->charIndex < len) {
                        story->charTimerMs -= STORY_TYPE_MS;
                        story->charIndex++;
                    }
                    g_holdTimerMs = 0;
                } else {
                    /* 当前行已显示完：停顿 700ms 后自动接下一行 */
                    g_holdTimerMs += dlt;
                    if (g_holdTimerMs >= STORY_LINE_HOLD_MS) {
                        g_holdTimerMs = 0;
                        flow_story_next();
                    }
                }
            }
        }
    }

    draw_story_background();
    story_draw_lines(story);

    /* 播完/跳过后由页面负责跳到对应页面（流程会先设置 phase） */
    if (story->finished) {
        story_set_font(20, false);  /* 离开前恢复普通字重 */
        story_route_when_finished();
    }

    settextstyle(20, 0, L"微软雅黑", 0, 0, FW_NORMAL, false, false, false);
}
