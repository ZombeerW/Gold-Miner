#include <easyx.h>
#include <stdio.h>
#include "render.hpp"

// 画方块 radius表示圆角半径，不填为0
void Draw_Panel(RectI rect, COLORREF fill, COLORREF border, int radius = 0)
{
    setlinestyle(PS_SOLID, 3);
    setlinecolor(border);
    setfillcolor(fill);
    fillroundrect(rect.x, rect.y, rect.right(), rect.bottom(), radius * 2, radius * 2);
}

void Draw_Text(char *text, int x, int y, int size, COLORREF color, int weight, const char *font)
{
    settextstyle(size, 0, font, 0, 0, weight, false, false, false);
    settextcolor(color);
    setbkmode(TRANSPARENT);
    outtextxy(x, y, text);
}

void Draw_Centered_Text(char *text, RectI rect, int size, COLORREF color, int weight, const char *font)
{
    settextstyle(size, 0, font, 0, 0, weight, false, false, false);
    settextcolor(color);
    setbkmode(TRANSPARENT);
    int textWidth = textwidth(text);
    int textHeight = textheight(text);
    int x = rect.x + rect.w /2 - textWidth / 2;
    int y = rect.y + rect.h / 2 - textHeight / 2;
    outtextxy(x, y, text);
}

void Draw_Menu(Game game, InputState *input)
{
    RectI panel{420, 340, 440, 350};
    Draw_Panel(panel, BROWN, BLACK, 16);
    Draw_Centered_Text("Get Ready", RectI{panel.x, panel.y, panel.w, 50}, 24, WHITE, FW_BOLD, "Consolas");
    // for (int i = 0; i < 3; ++i)
    // {
    //     const bool selected = (i == game.selectedMenu) || Hovered(input, Layout::MenuButton(i));
    //     const wchar_t *labels[3] = {L"开始游戏", L"玩法说明", L"退出游戏"};
    //     DrawButton(Layout::MenuButton(i), labels[i], selected, 26);
    // }
    Draw_Centered_Text("Press Up and Down to choose, Press Enter to confirm", RectI{panel.x, panel.y + 50, panel.w, 30}, 15, RGB(233, 212, 169), FW_NORMAL, "Consolas");
    Draw_Text("", SCREEN_W / 2, 715, 15, RGB(236, 220, 183), FW_NORMAL, "Microsoft YaHei");
}

void Render_Game(Game *game, InputState *input)
{
    switch (game->state)
    {
    case Menu:
    {
        Draw_Menu(*game, input);
        break;
    }
    }
}