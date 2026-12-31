/*==================================================

hook.hpp
钩子头文件

=================================================*/
#pragma once

#include <easyx.h>
#include "common.hpp"

const int HOOK_X = SCREEN_W / 2;
const int HOOK_Y = GROUND_Y - 20;
const int MAX_LEN = 650;                // 最大长度
const int MIN_LEN = 60;                 // 最短长度
const double ORI_SPEED = 600.0;         // 出钩速度
const double DEGREE = 70.0;             // 摆动角度
const double AMP = DEGREE * PI / 180.0; // 摆动弧度
const double OMEGA = 2.0;               // 角速度
const double HOOK_R = 4.0;             // 钩尖判定半径

enum HookState
{
    Swing,
    Extend,
    Back
};

struct Hook
{
    Vec2 ropeHead = {HOOK_X, HOOK_Y};
    Vec2 ropeTail = {HOOK_X, HOOK_Y};
    double len = MIN_LEN;
    double phase = 0.0;
    HookState state = Swing;
    // float stateTime = 0.0f;
    double speed = ORI_SPEED;

    int grabIndex = -1;    // 抓到物品的下标
    bool returned = false; // 刚刚回来
};

void Hook_Update(Hook *hook, float dt);

bool Set_Hook(Hook *hook);