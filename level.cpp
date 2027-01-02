
#include "common.hpp"
#include "level.hpp"
#include <stdio.h>

const int MAX_LEVEL = 5;

// number, target, time limit, total, small gold, medium gold, large gold, rock
const LevelConfig LEVELS[5] = {
    {1, 500, 60.0, 4 + 3 + 2 + 4 + 0, 4, 3, 2, 4, 0},
    {2, 2000, 60.0, 6 + 4 + 2 + 6 + 1, 6, 4, 2, 6, 1},
    {3, 4000, 60.0, 5 + 5 + 4 + 7 + 2, 5, 5, 4, 7, 2},
    {4, 7000, 60.0, 6 + 6 + 5 + 8 + 3, 6, 6, 5, 8, 3},
    {5, 10000, 60.0, 2 + 2 + 1 + 14 + 6, 2, 2, 1, 14, 6},
};

void Level_Init_State(LevelState *level, int number, float bonusTime)
{
    level->number = number;
    LevelConfig cfg = LEVELS[number - 1];
    level->target = cfg.target;
    level->itemNumber = cfg.itemCount;
    level->timeLimit = cfg.timeLimit + bonusTime;
    level->timeBonus = bonusTime;
}

ItemType Pick_Type(int *small, int *medium, int *large, int *rock, int *diamond, int total)
{

    int roll = rand() % total;
    // printf("%d %d %d %d %d\n", *small, *medium, *large, *rock, total);
    if (roll < *small)
    {
        (*small)--;
        return SmallGold;
    }
    roll -= *small;
    if (roll < *medium)
    {
        (*medium)--;
        return MediumGold;
    }
    roll -= *medium;
    if (roll < *large)
    {
        (*large)--;
        return LargeGold;
    }
    roll -= *large;
    if (roll < *rock)
    {
        (*rock)--;
        return Rock;
    }
    roll -= *rock;
    (*diamond)--;
    return Diamond;
}

bool Position_Free(Item *items, int num, Vec2 pos, float radius)
{
    Item item;
    for (int i = 0; i < num; i++)
    {
        item = items[i];
        float minDist = item.radius * item.scale + radius * (1.0f + SCALE_RANGE) + 9.0f;
        if (Distance_Sqr(item.pos, pos) < minDist * minDist)
            return false;
    }
    return true;
}

void Level_Build_Layout(int number, unsigned int seed, Item *items)
{
    int small = LEVELS[number - 1].smallGoldCount;
    int medium = LEVELS[number - 1].mediumGoldCount;
    int large = LEVELS[number - 1].largeGoldCount;
    int rock = LEVELS[number - 1].rockCount;
    int diamond = LEVELS[number - 1].diamondCout;
    int total = LEVELS[number - 1].itemCount;
    srand(seed);
    for (int i = 0; i < total; i++)
    {
        ItemType type = Pick_Type(&small, &medium, &large, &rock, &diamond, total - i);
        int radius = ITEMS[type].radius;
        int minX = MINE_LEFT + (int)radius + 14;
        int maxX = MINE_RIGHT - (int)radius - 14;
        int minY = MINE_TOP + (int)radius + 14;
        int maxY = MINE_BOTTOM - (int)radius - 14;

        Vec2 pos(0, 0);
        pos.x = rand() % (maxX - minX) + minX;
        pos.y = rand() % (maxY - minY) + minY;
        while (!Position_Free(items, i, pos, radius))
        {
            pos.x = rand() % (maxX - minX) + minX;
            pos.y = rand() % (maxY - minY) + minY;
        }

        Item item = Item_Create(type, pos, seed + i * 977 + number * 31); // 种子用于随机朝向、大小和问号袋，但现在还没编
        items[i] = item;
        // printf("%d %d %.1f %.2f\n", item.pos.x, item.pos.y, item.radius, item.scale);
    }
    printf("Generate Success!\n");
}