
#include "common.hpp"
#include "game.hpp"
#include "input.hpp"
#include "render.hpp"
#include <easyx.h>
#include <iostream>
#include <time.h>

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
    int x = (GetSystemMetrics(SM_CXSCREEN) - SCREEN_W) / 2;
    int y = (GetSystemMetrics(SM_CYSCREEN) - SCREEN_H) / 2;
    MoveWindow(hwnd, x, y, SCREEN_W, SCREEN_H, true);
    SetWindowText(hwnd, "Gold Miner");
    BeginBatchDraw();
    DrawLoadingScreen();

    InputState input;
    Input_Init(&input);

    Game game;
    Game_Init(&game);
    const clock_t frame = 1000 / FPS;
    int startTime = 0;
    int frameTime = 0;

    while (!input.windowClose && game.running)
    {
        startTime = clock();

        Input_Update(&input);
        if (input.windowClose)
            break;

        Game_Update(&game);
        if (!game.running)
            break;

        Render_Game(&game, &input);
        FlushBatchDraw();

        frameTime = clock() - startTime;
        if (frameTime > frame)
            Sleep(frame - frameTime);
    }

    // Game_Shutdown(&game);
    // RestoreCloseHandler(hwnd);
    EndBatchDraw();
    closegraph();
    return 0;
}