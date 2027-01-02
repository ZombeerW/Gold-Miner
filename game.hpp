/*========================================

game.hpp
游戏部分头文件
定义游戏过程中需要的变量类型

========================================*/
#pragma once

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
    Menu,
    Help,
    Introduce,
    Play,
    LevelClear,
    GameOver,
    GameClear,
    Shop,
};

struct Game
{
    bool running = true;
    GameState state = Menu;
    int score = 0;
    int selectedMenu = 0; // menu界面选择的选项
    float stateTime = 0.0;
    int remainTime = 0;
    int bonusScore = 0;
    bool recordUpdate = false;

    Hook hook;
    LevelState level;
    Item items[128];
};

void Game_Init(Game *game);                           // 初始化
void Game_Input_Update(Game *game, InputState input); // 输入更新
void Game_Fixed_Update(Game *game, float dt);         // 固有更新