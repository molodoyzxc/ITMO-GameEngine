#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "InputState.h"

class InputSystem
{
public:
    void BeginFrame();

    void ProcessMessage(UINT msg, WPARAM wParam, LPARAM lParam);

    const InputState &GetState() const;

    bool IsKeyDown(int key) const;

    bool IsKeyPressed(int key) const;

    bool IsLeftMouseDown() const;

    bool IsLeftMousePressed() const;

    bool IsRightMouseDown() const;

    bool IsRightMousePressed() const;

private:
    InputState state_{};
};
