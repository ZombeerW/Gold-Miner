/*===================================

common.hpp
存放全局常量、基础变量声明

===================================*/
#pragma once // 防止重复定义

#include <windows.h> // DWORD / GetTickCount 等 Windows 类型

// 窗口与布局
const int SCREEN_W = 1280; // 窗口宽
const int SCREEN_H = 800;  // 窗口高
const int HUD_Y = 96;      // 顶部信息栏高度
const int GROUND_Y = 240;  // 地表线
const int MINE_Y = 758;    // 地下区域边界（底部提示栏上方）

// 帧数
const int TARGET_FPS = 120;
const DWORD FRAME_TIME = 1000.0 / TARGET_FPS;

// 字体
inline const char *DEFAULT_FONT = "Consolas";

const double PI = 3.14159265358979323846f;

// 钩子
const int HOOK_X = SCREEN_W / 2;
const int HOOK_Y = GROUND_Y - 20;
const int MAX_LEN = 600;                // 最大长度
const int MIN_LEN = 60;                 // 最短长度
const double ORI_SPEED = 600.0;         // 出钩速度
const double DEGREE = 70.0;             // 摆动角度
const double AMP = DEGREE * PI / 180.0; // 摆动弧度
const double OMEGA = 2.0;               // 角速度

// 二维坐标及其运算
struct Vec2
{
    int x = 0;
    int y = 0;

    Vec2() = default;
    Vec2(int px, int py) : x(px), y(py) {}
};

inline Vec2 operator+(const Vec2 &a, const Vec2 &b) { return Vec2(a.x + b.x, a.y + b.y); }
inline Vec2 operator-(const Vec2 &a, const Vec2 &b) { return Vec2(a.x - b.x, a.y - b.y); }
inline Vec2 operator*(const Vec2 &a, int s) { return Vec2(a.x * s, a.y * s); }
inline Vec2 operator/(const Vec2 &a, int s) { return s == 0.0f ? a : Vec2(a.x / s, a.y / s); }
inline Vec2 &operator+=(Vec2 &a, const Vec2 &b)
{
    a.x += b.x;
    a.y += b.y;
    return a;
}
inline Vec2 &operator-=(Vec2 &a, const Vec2 &b)
{
    a.x -= b.x;
    a.y -= b.y;
    return a;
}
inline Vec2 &operator*=(Vec2 &a, int s)
{
    a.x *= s;
    a.y *= s;
    return a;
}

// 矩形及其运算
struct Rect
{
    int x = 0; // 左上角x
    int y = 0; // 左上角y
    int w = 0; // x轴长度
    int h = 0; // y轴长度

    int right() const { return x + w; }
    int bottom() const { return y + h; }
};