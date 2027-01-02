/**
 * 文件作用：剧情页：按句子播放剧情（带打字机效果），底部有「继续」「跳过」两个按钮，按键盘 Enter 也可以直接跳过整段剧情。
 */

#include <easyx.h>
#include "../Pages.h"
#include "../View.h"
#include "../../global/Const.h"
#include "../../global/GameRunTimeData.h"
#include "../../global/GameData.h"
#include "../../controller/GameFlow.h"
#include "../../utils/Audio.h"

/* 作用：刚进入本页时调用一次，把本页状态恢复成初始值 */
/* 用到的参数/数据：无参数；沿用 story_page_set_id 已写入的 runtimeData.game.story
*/
void story_page_enter(void) {
    /* story_id 在 story_page_set_id 里已经写进 state->story 了，这里不用清掉 */
}

/*
    作用：记下这次要播哪段剧情，并把剧情播放进度（句数、字数、打字机计时、finished）重置到第一句开头。
    怎么用：跳到剧情页之前调用；剧情编号见 enum StoryId（0 开场 / 1 胜利 / 2 失败鼓励）。
*/
/* 用到的参数/数据：参数 storyId；写 runtimeData.game.story.storyId / lineIndex / charIndex / charTimerMs / finished
   要用的函数/取数接口：由死亡自动播失败剧情或胜利页点「查看结局」前调用
   用到的宏/枚举：STORY_ID_OPENING / STORY_ID_VICTORY / STORY_ID_DEFEAT
*/
void story_page_set_id(int storyId) {
    /* TODO: 取 &runtimeData.game.story，写入 storyId，并把 lineIndex、charIndex、charTimerMs、finished 全部清零 */
    (void)storyId;
}

/* 作用：每帧画本页界面并处理鼠标点击 */
/* 用到的参数/数据：参数 dlt；读 runtimeData.game.story.storyId / lineIndex / charIndex / charTimerMs / finished、runtimeData.game.phase
   要用的函数/取数接口：data_story_count(storyId)、data_get_story_line(storyId, lineIndex)、flow_story_next、flow_story_skip、view_goto(PAGE_TUTORIAL / BATTLE / VICTORY / DEFEAT)、audio_play_sfx、peekmessage、GetAsyncKeyState(VK_RETURN) 或 WM_KEYDOWN、EasyX 绘制函数
   用到的宏/枚举：STORY_ID_OPENING / VICTORY / DEFEAT、PHASE_TUTORIAL、PHASE_BATTLE、MAX_STORY_LINES、MAX_TEXT_LEN
*/
void story_page_draw(int dlt) {
    (void)dlt;  /* 这一页暂时用不到帧间隔，先忽略，避免编译警告 */
    /* TODO 以后要做：
    1. 标题按 runtimeData.game.story.storyId 区分：STORY_ID_OPENING → 「前情提要」、STORY_ID_VICTORY → 「胜利结局」、STORY_ID_DEFEAT → 「失败鼓励」。
    2. 用 story.storyId 和 story.lineIndex 找到当前台词：用 data_story_count / data_get_story_line 查句数和说话人、台词，
       用 story.charIndex 截取前几个字（打字机效果），用 solidrectangle 画对话框底，用 outtextxy 写说话人和当前这句台词。
    3. 画「继续」和「跳过」两个按钮：
       鼠标左键点「继续」→ flow_story_next()；
       鼠标左键点「跳过」→ flow_story_skip()；
       另外按键盘 Enter（VK_RETURN）也直接调用 flow_story_skip() 跳过整段剧情。
    4. runtimeData.game.story.finished 变成 1 后，按 story.storyId / phase 跳页：
       - STORY_ID_OPENING：看 phase（PHASE_TUTORIAL → PAGE_TUTORIAL；PHASE_BATTLE → PAGE_BATTLE）；
       - STORY_ID_VICTORY：view_goto(PAGE_VICTORY)；
       - STORY_ID_DEFEAT：view_goto(PAGE_DEFEAT)。
       （失败鼓励剧情是玩家死亡时自动进入本页的：死亡 → 战斗/教程页看到 PHASE_DEFEAT 就跳 PAGE_STORY，播完/Enter 跳过后回失败页）
    */
}