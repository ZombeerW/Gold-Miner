#include <easyx.h>
#include <stdio.h>
#include "render.hpp"
#include "hitbox.hpp"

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

// 画钩子
void Draw_Hook(Hook hook)
{
    COLORREF fill = BLACK;
    int thickness = 2;
    Draw_Line(hook.ropeHead, hook.ropeTail, fill, thickness);
}

// 菜单
void Draw_Menu(Game game, InputState *input)
{
    // 标题
    Draw_Centered_Text("GOLD MINER", Rect{0, 0, SCREEN_W, 200}, 96, YELLOW, FW_HEAVY, DEFAULT_FONT);
    Draw_Hook(game.hook);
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

    Draw_Centered_Text("Click to start!",
                       Rect{panel.x, panel.y + 40, panel.w, 30}, 22, RGB(233, 212, 169), FW_NORMAL, DEFAULT_FONT);
}

// 帮助
void Draw_Help(Game game, InputState *input)
{
    Rect helpWindow = Rect{100, 100, SCREEN_W - 200, SCREEN_H - 200};
    Draw_Panel(helpWindow, YELLOW, BROWN, 44);

    Draw_Centered_Text("Press ESC to go back", Rect{helpWindow.x, helpWindow.bottom() - 40, helpWindow.w, 40}, 32, BLACK, 15, DEFAULT_FONT);
}

void Draw_Item(Game game, Item item)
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
    }
}

// 游戏背景
void Draw_World(Game game, InputState *input)
{
    Draw_Panel(Rect{0, 0, SCREEN_W, HUD_Y}, BLUE, BLUE, 0);                                                   // 顶部状态栏
    Draw_Panel(Rect{0, HUD_Y, SCREEN_W, GROUND_Y - HUD_Y}, LIGHTBLUE, LIGHTBLUE, 0);                          // 天空
    Draw_Panel(Rect{0, GROUND_Y, SCREEN_W, MINE_Y - GROUND_Y}, RGB(201, 151, 91), RGB(201, 151, 91), 0);      // 地1
    Draw_Panel(Rect{50, GROUND_Y, SCREEN_W - 100, MINE_Y - GROUND_Y}, RGB(118, 74, 44), RGB(118, 74, 44), 0); // 地2
    Draw_Hook(game.hook);                                                                                     // 钩子
    Draw_Panel(Rect{0, MINE_Y, SCREEN_W, SCREEN_H - MINE_Y}, BLUE, BLUE, 0);                                  // 底部状态栏

    char showedScore[64];
    snprintf(showedScore, sizeof(showedScore), "Score: %05d", game.score);
    Draw_Text(showedScore, 40, 30, 30, WHITE, FW_BOLD, DEFAULT_FONT);

    int itemNumber = game.level.itemNumber;
    Item *items = game.items;
    for (int i = 0; i < itemNumber; i++)
        if (items[i].active)
        {
            Draw_Item(game, items[i]);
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
        Draw_Menu(*game, input);
        break;
    }
    case Help:
    {
        Draw_Help(*game, input);
        break;
    }
    case Play:
    {
        Draw_World(*game, input);
    }
    }
}