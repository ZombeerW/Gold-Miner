/*===============================================

input.hpp
输入部分头文件
所有输入在 input.cpp 内转化为 InputState 类型变量

===============================================*/
#pragma once

#include "common.hpp"

struct InputState
{
    bool windowActive = false; // 窗口失焦
    bool focusLost = false;    // 窗口刚刚失焦
    bool windowClose = false;  // 窗口关闭

    bool keyDown[256] = {};     // 按键按下
    bool keyPressed[256] = {};  // 按键刚刚按下
    bool keyReleased[256] = {}; // 按键刚刚释放

    Vec2 mouse = {0.0, 0.0};
    bool mouseDown = false;
    bool mousePressed = false;
    bool mouseReleased = false;
    int wheel = 0;

    bool Down(int targetKey) const { return keyDown[targetKey] != 0; }
    bool Pressed(int targetKey) const { return keyPressed[targetKey] != 0; }
    bool Released(int targetKey) const { return keyReleased[targetKey] != 0; }
};

void Input_Init(InputState *input);   // 初始化
void Input_Update(InputState *input); // 更新
void Input_Clear(InputState *input);  // 转页面重置，防止按键跨页面触发