#include "Win32Window.h"

#include "../Input/InputSystem.h"

Win32Window::Win32Window(InputSystem &inputSystem)
    : inputSystem_(inputSystem)
{
}

Win32Window::~Win32Window()
{
    Destroy();
}

bool Win32Window::Create(uint32_t width, uint32_t height, const std::wstring &title)
{
    width_ = width;
    height_ = height;

    HINSTANCE instance = GetModuleHandleW(nullptr);

    const wchar_t *className = L"EngineWindowClass";

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = StaticWindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = className;

    RegisterClassExW(&wc);

    RECT rect{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    hwnd_ = CreateWindowExW(
        0,
        className,
        title.c_str(),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        nullptr,
        nullptr,
        instance,
        this
    );

    if (!hwnd_)
    {
        return false;
    }

    ShowWindow(hwnd_, SW_SHOW);
    UpdateWindow(hwnd_);

    return true;
}

void Win32Window::Destroy()
{
    if (hwnd_)
    {
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
    }
}

void Win32Window::PollEvents()
{
    MSG msg{};
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

bool Win32Window::ShouldClose() const
{
    return shouldClose_;
}

void *Win32Window::GetNativeHandle() const
{
    return hwnd_;
}

bool Win32Window::ConsumeResize(uint32_t &outWidth, uint32_t &outHeight)
{
    if (!resized_)
    {
        return false;
    }

    resized_ = false;
    outWidth = width_;
    outHeight = height_;
    return true;
}

LRESULT CALLBACK Win32Window::StaticWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    Win32Window *window = nullptr;

    if (msg == WM_NCCREATE)
    {
        const auto *createStruct = reinterpret_cast<CREATESTRUCTW *>(lParam);
        window = static_cast<Win32Window *>(createStruct->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
        window->hwnd_ = hwnd;
    }
    else
    {
        window = reinterpret_cast<Win32Window *>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }

    if (window)
    {
        return window->WindowProc(msg, wParam, lParam);
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT Win32Window::WindowProc(UINT msg, WPARAM wParam, LPARAM lParam)
{
    inputSystem_.ProcessMessage(msg, wParam, lParam);

    switch (msg)
    {
        case WM_CLOSE:
            shouldClose_ = true;
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
            return 0;

        case WM_DESTROY:
            shouldClose_ = true;
            PostQuitMessage(0);
            return 0;

        case WM_SIZE:
        {
            const uint32_t newWidth = static_cast<uint32_t>(LOWORD(lParam));
            const uint32_t newHeight = static_cast<uint32_t>(HIWORD(lParam));

            if (wParam != SIZE_MINIMIZED && newWidth > 0 && newHeight > 0)
            {
                width_ = newWidth;
                height_ = newHeight;
                resized_ = true;
            }
            return 0;
        }

        default:
            return DefWindowProcW(hwnd_, msg, wParam, lParam);
    }
}
