
#include <easyx.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#include "game.hpp"
#include "common.hpp"
#include "render.hpp"

static Game gameSnapshot;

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
    game->state = Introduce;
    game->hook = Hook();
    game->bonusScore = 0;
    game->recordUpdate = false;
    game->stateTime = 0.0f;
    game->remainTime = ceil(game->level.timeLimit - game->stateTime);

    gameSnapshot = *game;
}

void Start_New_Game(Game *game)
{
    game->score = 0;
    Start_Level(game, 1);
}

void Restart_Level(Game *game)
{
    *game = gameSnapshot;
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

// 过关菜单状态更新
void Clear_Menu_Update(Game *game, InputState input)
{
    game->selectedMenu = 3;
    for (int i = 0; i < 3; ++i)
    {
        if (Mouse_In(input.mouse, Menu_Button_Box(i)))
            game->selectedMenu = i;
    }

    if (input.mousePressed)
        switch (game->selectedMenu)
        {
        case 0:
        {
            game->score += game->bonusScore;
            game->bonusScore = 0;
            // game->state = Shop;
            Start_Level(game, game->level.number + 1);
            break;
        }
        case 1:
        {
            Restart_Level(game);
            break;
        }
        case 2:
        {
            Game_Init(game);
            break;
        }
        }
}

// 失败菜单状态更新
void Game_Over_Menu_Update(Game *game, InputState input)
{
    game->selectedMenu = 3;
    for (int i = 0; i < 3; ++i)
    {
        if (Mouse_In(input.mouse, Menu_Button_Box(i)))
            game->selectedMenu = i;
    }

    if (input.mousePressed)
        switch (game->selectedMenu)
        {
        case 0:
        {
            Start_New_Game(game);
            break;
        }
        case 1:
        {
            Restart_Level(game);
            break;
        }
        case 2:
        {
            Game_Init(game);
            break;
        }
        }
}

// 通关菜单状态更新
void Game_Clear_Menu_Update(Game *game, InputState input)
{
    game->selectedMenu = 3;
    for (int i = 0; i < 3; ++i)
    {
        if (Mouse_In(input.mouse, Menu_Button_Box(i)))
            game->selectedMenu = i;
    }

    if (input.mousePressed)
        switch (game->selectedMenu)
        {
        case 0:
        {
            Start_New_Game(game);
            break;
        }
        case 1:
        {
            Restart_Level(game);
            break;
        }
        case 2:
        {
            Game_Init(game);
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
        break;
    }
    case Introduce:
    {
        // 跳过关卡介绍
        if (game->stateTime > 0.7f && input.Pressed(VK_RETURN))
        {
            game->state = Play;
            game->stateTime = 0.0f;
        }
        break;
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
        break;
    }
    case LevelClear:
    {
        Clear_Menu_Update(game, input);
        break;
    }
    case GameOver:
    {
        Game_Over_Menu_Update(game, input);
        break;
    }
    case GameClear:
    {
        Game_Clear_Menu_Update(game, input);
        break;
    }
    }
}

// 抓取更新
void Grab_Update(Game *game)
{
    int minDistSqr = 0x7fffffff, minIndex = -1;

    int itemNumber = game->level.itemNumber;
    Item *items = game->items;
    for (int i = 0; i < itemNumber; i++)
        if (items[i].active && !items[i].grabbed)
        {
            float needDist = items[i].radius * items[i].scale + HOOK_R;
            int distSqr = Distance_Sqr(game->hook.ropeTail, items[i].pos);
            if (distSqr <= needDist * needDist && distSqr < minDistSqr)
            {
                minIndex = i;
                minDistSqr = distSqr;
            }
        }
    if (minIndex == -1)
        return;
    items[minIndex].grabbed = true;
    game->hook.grabIndex = minIndex;
    game->hook.state = Back;
    game->hook.speed = ORI_SPEED / (1 + items[minIndex].weight);
}

// 固有状态更新（如动画）
void Game_Fixed_Update(Game *game, float dt)
{
    game->stateTime += dt;
    game->remainTime = ceil(game->level.timeLimit - game->stateTime);
    switch (game->state)
    {
    case Menu:
    {
        // Miner_Update(&game->miner, dt);
        Hook_Update(&game->hook, dt);
        break;
    }
    case Help:
    {
        // Miner_Update(&game->miner, dt);
        Hook_Update(&game->hook, dt);
        break;
    }
    case Introduce:
    {
        // Miner_Update(&game->miner, dt);
        Hook_Update(&game->hook, dt);
        if (game->stateTime >= 2.7f)
        {
            game->state = Play;
            game->stateTime = 0.0f;
        }
        break;
    }
    case Play:
    {
        // Miner_Update(&game->miner, dt);
        Hook_Update(&game->hook, dt);
        if (game->hook.state == Back && game->hook.grabIndex != -1)
            game->items[game->hook.grabIndex].pos = game->hook.ropeTail;
        if (game->hook.state == Extend && game->hook.len > MIN_LEN + 10)
            Grab_Update(game);
        if (game->hook.returned)
        {
            game->hook.returned = false;
            int index = game->hook.grabIndex;
            if (index != -1)
            {
                game->score += game->items[index].value;
                game->items[index].grabbed = false;
                game->items[index].active = false;
                game->hook.grabIndex = -1;
            }
        }
        if (game->score >= game->level.target)
        {
            if (game->level.number == MAX_LEVELS)
            {
                game->state = GameClear;
                game->bonusScore = game->remainTime * 10;
                if (game->bonusScore + game->score > record)
                {
                    game->recordUpdate = true;
                    record = game->bonusScore + game->score;
                }
                game->stateTime = 0.0f;
            }
            else
            {
                game->state = LevelClear;
                game->bonusScore = game->remainTime * 10;
                game->stateTime = 0.0f;
            }
        }
        else if (game->stateTime >= game->level.timeLimit)
        {
            game->state = GameOver;
            game->stateTime = 0.0f;
        }
        break;
    }
    case LevelClear:
    {
        // Miner_Update(&game->miner, dt);
        break;
    }
    case GameOver:
    {
        // Miner_Update(&game->miner, dt);
        break;
    }
    case GameClear:
    {
        // Miner_Update(&game->miner, dt);
        break;
    }
    }
}