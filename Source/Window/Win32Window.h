#pragma once

#include "IWindow.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

class InputSystem;

class Win32Window final : public IWindow
{
public:
    explicit Win32Window(InputSystem &inputSystem);

    ~Win32Window() override;

    bool Create(uint32_t width, uint32_t height, const std::wstring &title) override;

    void Destroy() override;

    void PollEvents() override;

    bool ShouldClose() const override;

    void *GetNativeHandle() const override;

    bool ConsumeResize(uint32_t &outWidth, uint32_t &outHeight) override;

private:
    static LRESULT CALLBACK StaticWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    LRESULT WindowProc(UINT msg, WPARAM wParam, LPARAM lParam);

private:
    InputSystem &inputSystem_;
    HWND hwnd_ = nullptr;
    bool shouldClose_ = false;
    bool resized_ = false;
    uint32_t width_ = 0;
    uint32_t height_ = 0;
};
