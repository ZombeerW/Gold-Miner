#include <easyx.h>
#include <math.h>
#include <stdio.h>
#include "common.hpp"
#include "hook.hpp"

void Hook_Update(Hook *hook, float dt)
{
    // hook->stateTime += dt;

    switch (hook->state)
    {
    case Swing:
    {
        hook->phase += OMEGA * dt;
        if (hook->phase > PI * 2)
            hook->phase -= PI * 2;

        break;
    }
    case Extend:
    {
        hook->len = hook->len + hook->speed * dt;
        if (hook->len > MAX_LEN)
        {
            hook->len = MAX_LEN;
            hook->state = Back;
        }
        break;
    }
    case Back:
    {
        hook->len = hook->len - hook->speed * dt;
        if (hook->len < MIN_LEN)
        {
            hook->len = MIN_LEN;
            hook->state = Swing;
            hook->returned = true;
            hook->speed = ORI_SPEED;
        }
        break;
    }
    }

    // 绳子位置更新
    double theta = AMP * sin(hook->phase);
    double rope_x = hook->ropeHead.x + hook->len * sin(theta);
    double rope_y = hook->ropeHead.y + hook->len * cos(theta);
    if (rope_y < hook->ropeHead.y)
        rope_y = 2 * hook->ropeHead.y - rope_y;
    hook->ropeTail = Vec2{(int)rope_x, (int)rope_y};
}

bool Set_Hook(Hook *hook)
{
    if (hook->state != Swing)
        return false;
    hook->speed = ORI_SPEED;
    hook->state = Extend;
    return true;
}