#pragma once

#include <array>

struct InputState
{
    std::array<bool, 256> keys{};
    std::array<bool, 256> prevKeys{};

    bool leftMouseDown = false;
    bool prevLeftMouseDown = false;

    bool rightMouseDown = false;
    bool prevRightMouseDown = false;

    int mouseX = 0;
    int mouseY = 0;
};
