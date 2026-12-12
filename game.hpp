/*========================================

game.hpp
游戏部分头文件
定义游戏过程中需要的变量类型

========================================*/
#pragma once

#include "audio.hpp"
#include "common.hpp"
#include "hook.hpp"
#include "input.hpp"
#include "item.hpp"
#include "level.hpp"
#include "miner.hpp"
#include "shop.hpp"

enum GameState
{
    Closed,
    Menu
};

struct Game
{
    int running = 1;
    GameState state = Menu;
};

void Game_Init(Game *game); //初始化