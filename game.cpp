
#include <easyx.h>
#include <stdio.h>
#include <time.h>
#include "game.hpp"
#include "common.hpp"
#include "render.hpp"
#include "hitbox.hpp"

void Game_Init(Game *game)
{
    *game = Game();
    game->running = true;
    game->state = Menu;
}

// 判定鼠标指针在按钮上
bool Mouse_In(Vec2 mouse, Rect button)
{
    return (mouse.x >= button.x && mouse.x <= button.right() && mouse.y >= button.y && mouse.y <= button.bottom());
}

void Start_Level(Game *game, int number)
{
    unsigned int seed = time(NULL);
    Level_Init_State(&game->level, number, 0.0);
    game->level.seed = seed;

    Level_Build_Layout(number, seed, game->items);

    game->selectedMenu = 3;
    game->score = 0;
    game->state = Play;
    game->hook = Hook();
    game->stateTime = 0.0f;
}
// 菜单状态更新
void Menu_Update(Game *game, InputState input)
{
    game->selectedMenu = 3;
    for (int i = 0; i < 3; ++i)
    {
        if (Mouse_In(input.mouse, Menu_Button_Box(i)))
            game->selectedMenu = i;
    }
    if (input.Pressed(VK_ESCAPE))
        game->running = false;

    if (input.mousePressed)
        switch (game->selectedMenu)
        {
        case 0:
        {
            Start_Level(game, 1);
            break;
        }
        case 1:
        {
            game->state = Help;
            break;
        }
        case 2:
        {
            game->running = false;
            break;
        }
        }
}

// 输入相关更新
void Game_Input_Update(Game *game, InputState input)
{
    if (input.windowClose)
        game->running = false;

    switch (game->state)
    {
    case Menu:
    {
        Menu_Update(game, input);
        break;
    }
    case Help:
    {
        if (input.Pressed(VK_ESCAPE))
        {
            game->state = Menu;
            game->stateTime = 0.0f;
        }
    }
    case Play:
    {
        if (input.Pressed(VK_SPACE))
        {
            if (Set_Hook(&game->hook))
            {
                printf("hook!\n");
            }
        }
    }
    }
}

// 固有状态更新（如动画）
void Game_Fixed_Update(Game *game, float dt)
{
    game->stateTime += dt;
    switch (game->state)
    {
    case Menu:
        // Miner_Update(&game->miner, dt);
        Hook_Update(&game->hook, dt);
        break;

    case Help:
        // Miner_Update(&game->miner, dt);
        Hook_Update(&game->hook, dt);
        break;
    case Play:
        // Play_Update(game, dt);
        Hook_Update(&game->hook, dt);
        break;
    }
}