#pragma once

#include <memory>

#include "Config.h"
#include "Logger.h"
#include "Timer.h"
#include "EngineContext.h"
#include "../Input/InputSystem.h"
#include "../State/GameStateManager.h"

class IWindow;
class IRenderAdapter;

class Application
{
public:
    bool Initialize();

    int Run();

    void Shutdown();

private:
    bool CreateSystems();

    void DestroySystems();

private:
    bool running_ = false;

    EngineConfig config_{};
    Logger logger_{};
    Timer timer_{};
    InputSystem input_{};
    std::unique_ptr<IWindow> window_;
    std::unique_ptr<IRenderAdapter> renderer_;
    GameStateManager stateManager_{};
    EngineContext context_{};
};
