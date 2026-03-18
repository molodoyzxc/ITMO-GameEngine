#include "InputSystem.h"
#include <windowsx.h>

void InputSystem::BeginFrame()
{
    state_.prevKeys = state_.keys;
    state_.prevLeftMouseDown = state_.leftMouseDown;
    state_.prevRightMouseDown = state_.rightMouseDown;
}

void InputSystem::ProcessMessage(UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (wParam < 256)
            {
                state_.keys[static_cast<size_t>(wParam)] = true;
            }
            break;

        case WM_KEYUP:
        case WM_SYSKEYUP:
            if (wParam < 256)
            {
                state_.keys[static_cast<size_t>(wParam)] = false;
            }
            break;

        case WM_LBUTTONDOWN:
            state_.leftMouseDown = true;
            break;

        case WM_LBUTTONUP:
            state_.leftMouseDown = false;
            break;

        case WM_RBUTTONDOWN:
            state_.rightMouseDown = true;
            break;

        case WM_RBUTTONUP:
            state_.rightMouseDown = false;
            break;

        case WM_MOUSEMOVE:
            state_.mouseX = GET_X_LPARAM(lParam);
            state_.mouseY = GET_Y_LPARAM(lParam);
            break;

        default:
            break;
    }
}

const InputState &InputSystem::GetState() const
{
    return state_;
}

bool InputSystem::IsKeyDown(int key) const
{
    if (key < 0 || key >= 256)
    {
        return false;
    }
    return state_.keys[static_cast<size_t>(key)];
}

bool InputSystem::IsKeyPressed(int key) const
{
    if (key < 0 || key >= 256)
    {
        return false;
    }
    return state_.keys[static_cast<size_t>(key)] && !state_.prevKeys[static_cast<size_t>(key)];
}

bool InputSystem::IsLeftMouseDown() const
{
    return state_.leftMouseDown;
}

bool InputSystem::IsLeftMousePressed() const
{
    return state_.leftMouseDown && !state_.prevLeftMouseDown;
}

bool InputSystem::IsRightMouseDown() const
{
    return state_.rightMouseDown;
}

bool InputSystem::IsRightMousePressed() const
{
    return state_.rightMouseDown && !state_.prevRightMouseDown;
}
