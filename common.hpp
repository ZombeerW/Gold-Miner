/*===================================

common.hpp
存放全局常量、基础变量声明

===================================*/
#pragma once // 防止重复定义

// 窗口与布局
constexpr int SCREEN_W = 1280;  // 客户区宽
constexpr int SCREEN_H = 800;   // 客户区高
constexpr int HUD_H = 96;       // 顶部信息栏高度
constexpr int HUD_STRIP_Y = 96; // 目标进度条所在位置
constexpr int GROUND_Y = 240;   // 地表线
constexpr int MINE_LEFT = 18;   // 地下区域左边界
constexpr int MINE_RIGHT = SCREEN_W - 18;
constexpr int MINE_TOP = GROUND_Y + 8; // 地下区域上边界
constexpr int MINE_BOTTOM = 758;       // 地下区域下边界（底部提示栏上方）
constexpr int BOTTOM_H = 42;           // 底部操作提示栏高度

constexpr int FPS = 60; // 帧数

constexpr float PI_F = 3.14159265358979323846f;

// 二维坐标及其运算
struct Vec2
{
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float px, float py) : x(px), y(py) {}
};

inline Vec2 operator+(const Vec2 &a, const Vec2 &b) { return Vec2(a.x + b.x, a.y + b.y); }
inline Vec2 operator-(const Vec2 &a, const Vec2 &b) { return Vec2(a.x - b.x, a.y - b.y); }
inline Vec2 operator*(const Vec2 &a, float s) { return Vec2(a.x * s, a.y * s); }
inline Vec2 operator/(const Vec2 &a, float s) { return s == 0.0f ? a : Vec2(a.x / s, a.y / s); }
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
inline Vec2 &operator*=(Vec2 &a, float s)
{
    a.x *= s;
    a.y *= s;
    return a;
}

// 矩形及其运算
struct RectI
{
    int x = 0; // 左上角x
    int y = 0; // 左上角y
    int w = 0; // x轴长度
    int h = 0; // y轴长度

    int right() const { return x + w; }
    int bottom() const { return y + h; }
};