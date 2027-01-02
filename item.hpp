/*===================================

item.hpp
物品、道具头文件

===================================*/
#pragma once

#include "common.hpp"

const int SCALE_RANGE_PEECENT = 4;
const float SCALE_RANGE = 0.04f;

enum ItemType
{
    SmallGold,
    MediumGold,
    LargeGold,
    Rock,
    Diamond,
};

// 物品模板声明
struct ItemConfig
{
    const char *name; // 名字
    int baseValue;    // 基础价值
    float weight;     // 基础重量，数值越大收回越慢
    float radius;     // 碰撞圆形半径
};

const ItemConfig ITEMS[5] = {
    {"SmallGold", 60, 0.5f, 24.0f},
    {"MediumGold", 100, 1.0f, 36.0f},
    {"LargeGold", 200, 1.8f, 50.0f},
    {"Rock", 10, 3.0f, 40.0f},
    {"Diamond", 500, 0.6f, 20.0f}};

// 物品实例声明
struct Item
{
    ItemType type = SmallGold;
    Vec2 pos;
    unsigned int seed;     // 种子，控制福袋、图像旋转、大小微调
    float radius = 24.0f;  // 碰撞圆形半径
    float rotation = 0.0f; // 图像旋转角度
    float scale = 1.0f;    // 大小
    float weight = 0.0f;   // 重量
    int value = 0;         // 价值
    bool active = true;    // 是否可交互
    bool grabbed = false;  // 是否被拉
};

Item Item_Create(ItemType type, Vec2 pos, unsigned int seed); // 生成一个物品
