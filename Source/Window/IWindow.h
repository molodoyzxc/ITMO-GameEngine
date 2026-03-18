#pragma once

#include <cstdint>
#include <string>

class IWindow
{
public:
    virtual ~IWindow() = default;

    virtual bool Create(uint32_t width, uint32_t height, const std::wstring &title) = 0;

    virtual void Destroy() = 0;

    virtual void PollEvents() = 0;

    virtual bool ShouldClose() const = 0;

    virtual void *GetNativeHandle() const = 0;

    virtual bool ConsumeResize(uint32_t &outWidth, uint32_t &outHeight) = 0;
};
