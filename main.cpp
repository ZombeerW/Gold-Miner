
#include <easyx.h>
#include <stdio.h>
#include <time.h>
#include "common.hpp"
#include "game.hpp"
#include "input.hpp"
#include "render.hpp"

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

void Time_Control(DWORD frameStart)
{
    DWORD elapsed = GetTickCount() - frameStart;
    if (elapsed < FRAME_TIME)
    {
        DWORD sleepTime = FRAME_TIME - elapsed;
        if (sleepTime > 2)        // 剩余时间太小时 Sleep 不可靠
            Sleep(sleepTime - 1); // 留 1 ms 余量，避免睡过头
        // 用忙等待把最后一点时间补齐
        while (GetTickCount() - frameStart < FRAME_TIME)
            ;
    }
}

int main()
{
    srand((unsigned)time(NULL));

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
    DWORD frameStart = GetTickCount();

    while (!input.windowClose && game.running)
    {
        Input_Update(&input);
        if (input.windowClose)
            break;

        Game_Input_Update(&game, input);
        if (!game.running)
            break;
        Game_Fixed_Update(&game, 1.0 / TARGET_FPS);

        Render_Game(&game, &input);
        FlushBatchDraw();

        Time_Control(frameStart);
        frameStart = GetTickCount();
    }

    // Game_Shutdown(&game);
    // RestoreCloseHandler(hwnd);
    EndBatchDraw();
    closegraph();
    return 0;
}