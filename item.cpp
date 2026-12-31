#include "common.hpp"
#include "item.hpp"

Item Item_Create(ItemType type, Vec2 pos, unsigned int seed)
{
    Item item;
    item.seed = seed;
    item.type = type;
    item.pos = pos;
    ItemConfig def = ITEMS[type];
    item.radius = def.radius;
    item.value = def.baseValue;
    item.weight = def.weight;

    item.rotation = (seed % 360 * PI) / 180.0f;
    item.scale = 1.0f - SCALE_RANGE / 2 + seed % SCALE_RANGE_PEECENT / 100.0f; // 大小在0.98-1.02倍之间微调

    return item;
}