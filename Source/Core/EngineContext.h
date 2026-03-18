#pragma once

#include "Config.h"

class Logger;
class InputSystem;
class IRenderAdapter;
class IWindow;
class GameStateManager;

struct EngineContext
{
    Logger *logger = nullptr;
    InputSystem *input = nullptr;
    IRenderAdapter *renderer = nullptr;
    IWindow *window = nullptr;
    GameStateManager *stateManager = nullptr;
    EngineConfig *config = nullptr;
    bool *running = nullptr;
};
