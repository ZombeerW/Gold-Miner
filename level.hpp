/*

关卡配置头文件

*/
#pragma once

#include "common.hpp"
#include "item.hpp"

const int MAX_LEVELS = 5;

// 关卡配置
struct LevelConfig
{
    int number = 1;
    int target = 650;
    float timeLimit = 60.0f;
    int itemCount = 14;
    int smallGoldCount = 1;
    int mediumGoldCount = 1;
    int largeGoldCount = 1;
};

// 关卡状态
struct LevelState
{
    unsigned int seed;
    int number = 1;
    int target = 650;
    int itemNumber = 0;
    float timeLimit = 60.0f;
    float timeRemaining = 60.0f;
    int earned = 0;
    bool goalReached = false;
};

void Level_Init_State(LevelState *level, int number, float bonusTime); // 数量初始化
void Level_Build_Layout(int number, unsigned int seed, Item *items);   // 搭建