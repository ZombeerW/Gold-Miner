#include "input.hpp"
#include "common.hpp"
#include <cstring>
#include <easyx.h>

void Input_Init(InputState *input) // 初始化
{
    *input = InputState();
    input->windowActive = true;
}
void Input_Update(InputState *input) // 更新
{
    Input_Clear(input);
    input->focusLost = false;

    if (!IsWindow(GetHWnd()))
    {
        input->windowClose = true;
        return;
    }

    ExMessage msg;
    while (peekmessage(&msg, EX_MOUSE | EX_KEY | EX_WINDOW))
    {
        switch (msg.message)
        {
        case WM_KEYDOWN: // 按下的按键
        {
            int key = msg.vkcode;
            if (!input->keyDown[key] || !msg.prevdown) // 判定按键是否被长时间按下
                input->keyPressed[key] = true;
            input->keyDown[key] = true;
            break;
        }
        case WM_KEYUP: // 抬起的按键
        {
            int key = msg.vkcode;
            input->keyReleased[key] = true;
            input->keyDown[key] = false;
            break;
        }
        case WM_MOUSEMOVE:
        {
            input->mouse.x = msg.x;
            input->mouse.y = msg.y;
            break;
        }
        case WM_LBUTTONDOWN:
        {
            if (!input->mouseDown)
                input->mousePressed = true;
            input->mouseDown = true;
            break;
        }
        case WM_LBUTTONUP:
        {
            if (input->mouseDown)
                input->mouseReleased = true;
            input->mouseDown = false;
            break;
        }
        }
    }
}
void Input_Clear(InputState *input) // 重置（不需要重置down类状态变量）
{
    std::memset(input->keyPressed, 0, sizeof(input->keyPressed));
    std::memset(input->keyReleased, 0, sizeof(input->keyReleased));
    input->mousePressed = false;
    input->mouseReleased = false;
    input->wheel = 0;
}