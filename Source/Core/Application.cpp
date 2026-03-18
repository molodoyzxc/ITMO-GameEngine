#include "Application.h"

#include <memory>
#include <string>

#include "../Window/Win32Window.h"
#include "../Render/IRenderAdapter.h"
#include "../Render/RenderFactory.h"
#include "../State/MenuState.h"

bool Application::Initialize()
{
    config_ = Config::LoadFromFile("../../Config/Engine_config.json");

    if (!logger_.Initialize("engine.log"))
    {
        return false;
    }

    logger_.Info("Application initialization started");

    if (!CreateSystems())
    {
        logger_.Error("Failed to create systems");
        return false;
    }

    context_.logger = &logger_;
    context_.input = &input_;
    context_.renderer = renderer_.get();
    context_.window = window_.get();
    context_.stateManager = &stateManager_;
    context_.config = &config_;
    context_.running = &running_;

    stateManager_.ChangeState(std::make_unique<MenuState>(), context_);

    running_ = true;
    timer_.Reset();

    logger_.Info("Application initialized successfully");
    return true;
}

int Application::Run()
{
    logger_.Info("Main loop started");

    while (running_ && !window_->ShouldClose())
    {
        input_.BeginFrame();
        window_->PollEvents();

        uint32_t newWidth = 0;
        uint32_t newHeight = 0;
        if (window_->ConsumeResize(newWidth, newHeight))
        {
            if (newWidth > 0 && newHeight > 0)
            {
                renderer_->Resize(newWidth, newHeight);
                logger_.Info("Renderer resized to " + std::to_string(newWidth) + "x" + std::to_string(newHeight));
            }
        }

        const float dt = timer_.Tick();

        stateManager_.HandleInput(context_, dt);
        stateManager_.Update(context_, dt);

        renderer_->BeginFrame(config_.clearColor);
        stateManager_.Render(context_);
        renderer_->EndFrame();
    }

    logger_.Info("Main loop finished");
    return 0;
}

void Application::Shutdown()
{
    logger_.Info("Application shutdown started");
    DestroySystems();
    logger_.Info("Application shutdown finished");
    logger_.Shutdown();
}

bool Application::CreateSystems()
{
    window_ = std::make_unique<Win32Window>(input_);
    if (!window_->Create(
        static_cast<uint32_t>(config_.windowWidth),
        static_cast<uint32_t>(config_.windowHeight),
        config_.windowTitle))
    {
        logger_.Error("Failed to create window");
        return false;
    }

    renderer_ = RenderFactory::CreateRenderer(config_.renderer, logger_);
    if (!renderer_)
    {
        logger_.Error("Failed to create renderer");
        return false;
    }

    if (!renderer_->Initialize(
        window_->GetNativeHandle(),
        static_cast<uint32_t>(config_.windowWidth),
        static_cast<uint32_t>(config_.windowHeight)))
    {
        logger_.Error("Renderer initialization failed");
        return false;
    }

    return true;
}

void Application::DestroySystems()
{
    stateManager_.Clear(context_);

    if (renderer_)
    {
        renderer_->Shutdown();
        renderer_.reset();
    }

    if (window_)
    {
        window_->Destroy();
        window_.reset();
    }
}
