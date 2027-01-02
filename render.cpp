#include <easyx.h>
#include <math.h>
#include <stdio.h>
#include "render.hpp"

// 画方块 radius表示圆角半径，不填为0
void Draw_Panel(Rect rect, COLORREF fill, COLORREF border, int radius = 0)
{
    setlinestyle(PS_SOLID, 3);
    setlinecolor(border);
    setfillcolor(fill);
    fillroundrect(rect.x, rect.y, rect.right(), rect.bottom(), radius * 2, radius * 2);
}

// 画圆
void Draw_Circle(Vec2 center, int r, COLORREF fill, COLORREF border)
{
    setlinestyle(PS_SOLID, 3);
    setlinecolor(border);
    setfillcolor(fill);
    fillcircle(center.x, center.y, r);
}

// 画线
void Draw_Line(Vec2 startPoint, Vec2 endPoint, COLORREF fill, int thickness)
{
    setlinecolor(fill);
    setlinestyle(PS_SOLID, thickness);
    line(startPoint.x, startPoint.y, endPoint.x, endPoint.y);
}

// 打印文字
void Draw_Text(const char *text, int x, int y, int size, COLORREF color, int weight, const char *font)
{
    settextstyle(size, 0, font, 0, 0, weight, false, false, false);
    settextcolor(color);
    setbkmode(TRANSPARENT);
    outtextxy(x, y, text);
}

// 打印居中文字
void Draw_Centered_Text(const char *text, Rect rect, int size, COLORREF color, int weight, const char *font)
{
    settextstyle(size, 0, font, 0, 0, weight, false, false, false);
    settextcolor(color);
    setbkmode(TRANSPARENT);
    int textWidth = textwidth(text);
    int textHeight = textheight(text);
    int x = rect.x + rect.w / 2 - textWidth / 2;
    int y = rect.y + rect.h / 2 - textHeight / 2;
    outtextxy(x, y, text);
}

// 画按钮
void Draw_Button(Rect buttonSize, const char *text, int textSize, bool selected)
{
    COLORREF fill = selected ? RGB(255, 202, 66) : RGB(118, 74, 44);
    COLORREF border = selected ? RGB(255, 245, 177) : RGB(201, 151, 91);
    COLORREF textColor = selected ? BLACK : WHITE;
    Draw_Panel(buttonSize, fill, border, 14);

    // 左侧小圆点，模仿木质按钮的钉子
    fill = selected ? RGB(173, 111, 23) : RGB(81, 48, 31);
    border = selected ? RGB(255, 240, 157) : RGB(75, 45, 30);
    Draw_Circle(Vec2{buttonSize.x + 22, buttonSize.y + buttonSize.h / 2}, 4, fill, border);
    Draw_Circle(Vec2{buttonSize.right() - 22, buttonSize.y + buttonSize.h / 2}, 4, fill, border);

    Draw_Centered_Text(text, buttonSize, textSize, textColor, 15, DEFAULT_FONT);
}

// 画矿工
void Draw_Miner(int centerX, int footY)
{
    const COLORREF skin = RGB(255, 206, 160);
    const COLORREF coat = RGB(130, 82, 45);
    const COLORREF inner = RGB(255, 232, 170);
    const COLORREF pants = RGB(62, 74, 100);

    // 腿
    Draw_Line(Vec2{centerX - 12, footY - 36}, Vec2{centerX - 12, footY - 4}, pants, 8);
    Draw_Line(Vec2{centerX + 12, footY - 36}, Vec2{centerX + 12, footY - 4}, pants, 8);

    // 外套
    Draw_Panel(Rect{centerX - 28, footY - 82, 56, 48}, coat, RGB(85, 52, 28), 14);

    // 内衣
    Draw_Panel(Rect{centerX - 11, footY - 80, 22, 44}, inner, inner, 6);

    // 手臂
    Draw_Line(Vec2{centerX - 24, footY - 72}, Vec2{centerX - 42, footY - 48}, coat, 8);
    Draw_Line(Vec2{centerX + 24, footY - 72}, Vec2{centerX + 42, footY - 48}, coat, 8);

    // 安全帽
    Draw_Circle(Vec2{centerX, footY - 104}, 24, RGB(255, 198, 44), RGB(150, 100, 10));

    // 脸
    Draw_Circle(Vec2{centerX, footY - 94}, 18, skin, RGB(230, 170, 120));

    // 头灯
    Draw_Circle(Vec2{centerX, footY - 118}, 5, RGB(255, 248, 200), RGB(150, 100, 10));

    // 眼睛
    Draw_Circle(Vec2{centerX - 6, footY - 96}, 2, RGB(35, 25, 20), RGB(35, 25, 20));
    Draw_Circle(Vec2{centerX + 6, footY - 96}, 2, RGB(35, 25, 20), RGB(35, 25, 20));
}

// 画钩子
void Draw_Hook(Hook hook)
{
    COLORREF fill = BLACK;
    int thickness = 2;
    Draw_Line(hook.ropeHead, hook.ropeTail, fill, thickness);
}

// 画物品
void Draw_Item(Item item)
{
    switch (item.type)
    {
    case SmallGold:
    case MediumGold:
    case LargeGold:
    {
        Draw_Circle(item.pos, item.radius * item.scale, YELLOW, BLACK);
        break;
    }
    case Rock:
    {
        Draw_Circle(item.pos, item.radius * item.scale, DARKGRAY, BLACK);
        break;
    }
    case Diamond:
    {
        Draw_Circle(item.pos, item.radius * item.scale, LIGHTBLUE, BLACK);
        break;
    }
    }
}

// 菜单
void Draw_Menu(Game game)
{
    // 标题
    Draw_Centered_Text("GOLD MINER", Rect{0, 0, SCREEN_W, 200}, 96, YELLOW, FW_HEAVY, DEFAULT_FONT);

    // 矿工
    Draw_Miner(1000, 200);

    // 记录
    if (record)
    {
        settextstyle(44, 0, DEFAULT_FONT);
        char showedTarget[64];
        sprintf(showedTarget, "Record : %d", record);
        Draw_Text(showedTarget, SCREEN_W / 2 - textwidth("Record "), 260, 44, WHITE, FW_HEAVY, DEFAULT_FONT);
    }

    // 选项栏
    Rect panel{420, 340, 440, 350};
    Draw_Panel(panel, BROWN, BLACK, 16);
    Draw_Centered_Text("Get Ready?",
                       Rect{panel.x, panel.y, panel.w, 50}, 24, WHITE, FW_BOLD, DEFAULT_FONT);

    // 按钮
    const char *labels[3] = {"Start Game", "Guide", "Exit"};
    for (int i = 0; i < 3; ++i)
    {
        Draw_Button(Menu_Button_Box(i), labels[i], 26, (i == game.selectedMenu));
    }

    Draw_Centered_Text("Click to start!", Rect{panel.x, panel.y + 40, panel.w, 30}, 22, RGB(233, 212, 169), FW_NORMAL, DEFAULT_FONT);
}

// 帮助
void Draw_Help(Game game)
{
    Rect helpWindow = Rect{100, 100, SCREEN_W - 200, SCREEN_H - 200};
    Draw_Panel(helpWindow, YELLOW, BROWN, 44);

    Draw_Centered_Text("Press ESC to go back", Rect{helpWindow.x, helpWindow.bottom() - 40, helpWindow.w, 40}, 32, BLACK, 15, DEFAULT_FONT);
}

// 关卡介绍
void Draw_Introduce(Game game)
{
    int windowWidth = 700;
    int windowHeight = 300;
    Rect introduceWindow = Rect{(SCREEN_W - windowWidth) / 2, (SCREEN_H - windowHeight) / 2, windowWidth, windowHeight};
    Draw_Panel(introduceWindow, BROWN, YELLOW, 32);

    char showedlevel[64];
    sprintf(showedlevel, "Level %d", game.level.number);
    Draw_Centered_Text(showedlevel, Rect{introduceWindow.x, introduceWindow.y, introduceWindow.w, 100}, 54, WHITE, 18, DEFAULT_FONT);

    settextstyle(44, 0, DEFAULT_FONT);
    char showedTarget[64];
    sprintf(showedTarget, "Target : %d", game.level.target);
    Draw_Text(showedTarget, SCREEN_W / 2 - textwidth("Target "), introduceWindow.y + 100, 44, WHITE, 14, DEFAULT_FONT);

    char showedTimeLimit[64];
    if (game.level.timeBonus > 0.0f)
        sprintf(showedTimeLimit, "Time Limit : %.1f + %.1fs", game.level.timeLimit - game.level.timeBonus, game.level.timeBonus);
    else
        sprintf(showedTimeLimit, "Time Limit : %.1fs", game.level.timeLimit);
    Draw_Text(showedTimeLimit, SCREEN_W / 2 - textwidth("Time Limit "), introduceWindow.y + 180, 44, WHITE, 14, DEFAULT_FONT);

    if (game.stateTime > 0.7f)
    {
        Draw_Centered_Text("Press Enter to skip.", Rect{introduceWindow.x, introduceWindow.y + 250, introduceWindow.w, 50}, 32, LIGHTGRAY, 12, DEFAULT_FONT);
    }
}

// 游戏背景
void Draw_World(Game game)
{
    Draw_Panel(Rect{0, 0, SCREEN_W, HUD_Y}, BLUE, BLUE, 0);                                                   // 顶部状态栏
    Draw_Panel(Rect{0, HUD_Y, SCREEN_W, GROUND_Y - HUD_Y}, LIGHTBLUE, LIGHTBLUE, 0);                          // 天空
    Draw_Panel(Rect{0, GROUND_Y, SCREEN_W, MINE_Y - GROUND_Y}, RGB(201, 151, 91), RGB(201, 151, 91), 0);      // 地1
    Draw_Panel(Rect{50, GROUND_Y, SCREEN_W - 100, MINE_Y - GROUND_Y}, RGB(118, 74, 44), RGB(118, 74, 44), 0); // 地2
    Draw_Panel(Rect{0, MINE_Y, SCREEN_W, SCREEN_H - MINE_Y}, BLUE, BLUE, 0);                                  // 底部状态栏
    Draw_Miner(HOOK_X, GROUND_Y);                                                                             // 矿工
    Draw_Hook(game.hook);                                                                                     // 钩子
    int itemNumber = game.level.itemNumber;
    Item *items = game.items;
    for (int i = 0; i < itemNumber; i++)
        if (items[i].active)
        {
            Draw_Item(items[i]);
        }
}

// 游戏上方UI
void Draw_HUD(Game game)
{

    // 分数
    char showedScore[64];
    sprintf(showedScore, "Score: %06d", game.score);
    Draw_Text(showedScore, 40, 30, 30, WHITE, FW_BOLD, DEFAULT_FONT);

    // 目标
    char showedTarget[64];
    sprintf(showedTarget, "Target: %06d", game.level.target);
    Draw_Text(showedTarget, 80 + textwidth(showedScore), 30, 30, WHITE, FW_BOLD, DEFAULT_FONT);

    // 关卡
    char showedNumber[64];
    sprintf(showedNumber, "Level: %d / 5", game.level.number);
    Draw_Text(showedNumber, (SCREEN_W - textwidth(showedNumber)) / 2, 30, 30, WHITE, FW_BOLD, DEFAULT_FONT);

    // 剩余时间]
    if (game.state == Introduce)
    {
        char showedTime[64];
        int remainTime = game.level.timeLimit;
        sprintf(showedTime, "Remaining Time: %02d:%02d", remainTime / 60, remainTime % 60);
        Draw_Text(showedTime, 1240 - textwidth(showedTime), 30, 30, LIGHTBLUE, FW_BOLD, DEFAULT_FONT);
    }
    else
    {
        char showedTime[64];
        int remainTime = game.remainTime;
        sprintf(showedTime, "Remaining Time: %02d:%02d", remainTime / 60, remainTime % 60);
        Draw_Text(showedTime, 1240 - textwidth(showedTime), 30, 30, (remainTime <= 10 && remainTime - (game.level.timeLimit - game.stateTime) < 0.5f) ? RED : WHITE, FW_BOLD, DEFAULT_FONT);
    }
}

// 过关界面
void Draw_Level_Clear(Game game)
{
    Draw_Centered_Text("Level Clear!", Rect{0, 0, SCREEN_W, 120}, 96, YELLOW, FW_HEAVY, DEFAULT_FONT);

    // 分数
    char showedScore[64];
    settextstyle(48, 0, DEFAULT_FONT);
    sprintf(showedScore, "Base Score : %6d", game.score);
    Draw_Text(showedScore, SCREEN_W / 2 - textwidth("Base Score "), 120, 48, WHITE, FW_HEAVY, DEFAULT_FONT);
    sprintf(showedScore, "Bonus Score : %6d = %ds * 10 ", game.bonusScore, game.bonusScore / 10);
    Draw_Text(showedScore, SCREEN_W / 2 - textwidth("Bonus Score "), 180, 48, WHITE, FW_HEAVY, DEFAULT_FONT);
    sprintf(showedScore, "Final Score : %6d", game.score + game.bonusScore);
    Draw_Text(showedScore, SCREEN_W / 2 - textwidth("Final Score "), 240, 48, WHITE, FW_HEAVY, DEFAULT_FONT);

    // 选项栏
    Rect panel{420, 340, 440, 350};
    Draw_Panel(panel, BROWN, BLACK, 16);
    Draw_Centered_Text("Good Job!",
                       Rect{panel.x, panel.y, panel.w, 50}, 24, WHITE, FW_BOLD, DEFAULT_FONT);

    // 按钮
    const char *labels[3] = {"Next Level", "Restart", "Back to Menu"};
    for (int i = 0; i < 3; ++i)
    {
        Draw_Button(Menu_Button_Box(i), labels[i], 26, (i == game.selectedMenu));
    }
}

// 失败界面
void Draw_Game_Over(Game game)
{
    Draw_Centered_Text("Game Over!", Rect{0, 0, SCREEN_W, 120}, 96, YELLOW, FW_HEAVY, DEFAULT_FONT);

    // 分数
    char showedScore[64];
    settextstyle(48, 0, DEFAULT_FONT);
    sprintf(showedScore, "Final Score : %6d", game.score);
    Draw_Text(showedScore, SCREEN_W / 2 - textwidth("Final Score "), 160, 48, WHITE, FW_HEAVY, DEFAULT_FONT);

    // 选项栏
    Rect panel{420, 340, 440, 350};
    Draw_Panel(panel, BROWN, BLACK, 16);
    Draw_Centered_Text("Try Harder!",
                       Rect{panel.x, panel.y, panel.w, 50}, 24, WHITE, FW_BOLD, DEFAULT_FONT);

    // 按钮
    const char *labels[3] = {"New Game", "Restart", "Back to Menu"};
    for (int i = 0; i < 3; ++i)
    {
        Draw_Button(Menu_Button_Box(i), labels[i], 26, (i == game.selectedMenu));
    }
}

void Draw_Game_Clear(Game game)
{
    Draw_Centered_Text("Game Clear!", Rect{0, 0, SCREEN_W, 120}, 96, YELLOW, FW_HEAVY, DEFAULT_FONT);

    // 分数
    char showedScore[64];
    settextstyle(48, 0, DEFAULT_FONT);
    sprintf(showedScore, "Base Score : %6d", game.score);
    Draw_Text(showedScore, SCREEN_W / 2 - textwidth("Base Score "), 120, 48, WHITE, FW_HEAVY, DEFAULT_FONT);
    sprintf(showedScore, "Bonus Score : %6d = %ds * 10 ", game.bonusScore, game.bonusScore / 10);
    Draw_Text(showedScore, SCREEN_W / 2 - textwidth("Bonus Score "), 180, 48, WHITE, FW_HEAVY, DEFAULT_FONT);
    sprintf(showedScore, "Final Score : %6d", game.score + game.bonusScore);
    Draw_Text(showedScore, SCREEN_W / 2 - textwidth("Final Score "), 240, 48, WHITE, FW_HEAVY, DEFAULT_FONT);
    if (game.recordUpdate)
        Draw_Text("New Record!", SCREEN_W / 2 + 20, 292, 40, YELLOW, FW_HEAVY, DEFAULT_FONT);

    // 选项栏
    Rect panel{420, 340, 440, 350};
    Draw_Panel(panel, BROWN, BLACK, 16);
    Draw_Centered_Text("Congratulations!",
                       Rect{panel.x, panel.y, panel.w, 50}, 24, WHITE, FW_BOLD, DEFAULT_FONT);

    // 按钮
    const char *labels[3] = {"New Game", "Restart", "Back to Menu"};
    for (int i = 0; i < 3; ++i)
    {
        Draw_Button(Menu_Button_Box(i), labels[i], 26, (i == game.selectedMenu));
    }
}

void Render_Game(Game *game, InputState *input)
{
    setbkcolor(RGB(23, 15, 11));
    cleardevice();
    setbkmode(TRANSPARENT);

    switch (game->state)
    {
    case Menu:
    {
        Draw_Menu(*game);
        break;
    }
    case Help:
    {
        Draw_Help(*game);
        break;
    }
    case Introduce:
    {
        Draw_World(*game);
        Draw_HUD(*game);
        Draw_Introduce(*game);
        break;
    }
    case Play:
    {
        Draw_World(*game);
        Draw_HUD(*game);
        break;
    }
    case LevelClear:
    {
        Draw_Level_Clear(*game);
        break;
    }
    case GameOver:
    {
        Draw_Game_Over(*game);
        break;
    }
    case GameClear:
    {
        Draw_Game_Clear(*game);
        break;
    }
    }
}