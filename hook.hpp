/*==================================================

hook.hpp
钩子头文件

=================================================*/
#pragma once

#include <easyx.h>
#include "common.hpp"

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
};


void Hook_Update(Hook *hook, float dt);

bool Set_Hook(Hook *hook);