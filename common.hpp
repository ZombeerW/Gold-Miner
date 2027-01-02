/*===================================

common.hpp
存放全局常量、基础变量声明

===================================*/
#pragma once // 防止重复定义

#include <windows.h>

// 窗口与布局
const int SCREEN_W = 1280; // 窗口宽
const int SCREEN_H = 800;  // 窗口高
const int HUD_Y = 96;      // 顶部信息栏高度
const int GROUND_Y = 240;  // 地表线
const int MINE_Y = 758;    // 地下区域边界（底部提示栏上方）

// 物品生成区
const int MINE_LEFT = 80;
const int MINE_RIGHT = 1200;
const int MINE_TOP = 300;
const int MINE_BOTTOM = 700;

// 帧数
const int TARGET_FPS = 120;
const DWORD FRAME_TIME = 1000.0 / TARGET_FPS;

// 字体
inline const char *DEFAULT_FONT = "Consolas";

const double PI = 3.14159265358979323846f;

// 记录
extern int record;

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
inline float Distance_Sqr(Vec2 a, Vec2 b)
{
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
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

// 按钮碰撞箱
inline Rect Menu_Button_Box(int index)
{
    return Rect{470, 424 + index * 82, 340, 60};
}