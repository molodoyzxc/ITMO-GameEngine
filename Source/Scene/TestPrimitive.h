#pragma once

#include "Transform2D.h"

struct TestPrimitive
{
    Transform2D transform{};
    float color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
};
