
#include "common.hpp"
#include "game.hpp"
#include "input.hpp"
#include "render.hpp"
#include <easyx.h>
#include <iostream>

void DrawLoadingScreen()
{
    setbkcolor(RGB(47, 29, 20));
    cleardevice();
    setbkmode(TRANSPARENT);
    settextcolor(RGB(255, 226, 139));
    settextstyle(42, 0, "Consolas", 0, 0, FW_BOLD, false, false, false);

    outtextxy((SCREEN_W - textwidth("GOLD MINER")) / 2, 330, "GOLD MINER");

    settextcolor(RGB(224, 201, 162));
    settextstyle(18, 0, "Microsoft YaHei", 0, 0, FW_NORMAL, false, false, false);
    outtextxy((SCREEN_W - textwidth("Loading...")) / 2, 398, "Loading...");
    FlushBatchDraw();
}

int main()
{
    HWND hwnd = initgraph(SCREEN_W, SCREEN_H, EX_NOMINIMIZE);
    SetWindowText(hwnd, "Gold Miner");
    BeginBatchDraw();
    DrawLoadingScreen();

    InputState input;
    Input_Init(&input);

    Game game;
    Game_Init(&game);

    while (!input.windowClose && !game.running)
    {
        Input_Update(&input);
        if (input.windowClose)
            break;
        
    }

    // Game_Shutdown(&game);
    // RestoreCloseHandler(hwnd);
    EndBatchDraw();
    closegraph();
    return 0;
}