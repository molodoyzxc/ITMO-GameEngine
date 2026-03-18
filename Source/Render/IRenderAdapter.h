#pragma once

#include <cstdint>

#include "../Scene/TestPrimitive.h"

class IRenderAdapter
{
public:
    virtual ~IRenderAdapter() = default;

    virtual bool Initialize(void *nativeWindowHandle, uint32_t width, uint32_t height) = 0;

    virtual void Shutdown() = 0;

    virtual void BeginFrame(const float clearColor[4]) = 0;

    virtual void DrawTestPrimitive(const TestPrimitive &primitive) = 0;

    virtual void EndFrame() = 0;

    virtual void Resize(uint32_t width, uint32_t height) = 0;
};
