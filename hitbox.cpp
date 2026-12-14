#include <easyx.h>
#include "common.hpp"

Rect Menu_Button_Box(int index)
{
    return Rect{470, 424 + index * 82, 340, 60};
}