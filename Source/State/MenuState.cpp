#include "MenuState.h"

#include <memory>

#include "../Core/EngineContext.h"
#include "../Core/Logger.h"
#include "../Input/InputSystem.h"
#include "../Render/IRenderAdapter.h"
#include "GameStateManager.h"
#include "GameplayState.h"

void MenuState::OnEnter(EngineContext &context)
{
    primitive_.transform.x = 0.0f;
    primitive_.transform.y = 0.0f;
    primitive_.transform.scale = 1.0f;
    primitive_.transform.rotation = 0.0f;

    primitive_.color[0] = 1.0f;
    primitive_.color[1] = 0.9f;
    primitive_.color[2] = 0.2f;
    primitive_.color[3] = 1.0f;

    context.logger->Info("Entered MenuState press Enter to start");
}

void MenuState::OnExit(EngineContext &context)
{
    context.logger->Info("Exited MenuState");
}

void MenuState::HandleInput(EngineContext &context, GameStateManager &manager, float /*dt*/)
{
    if (context.input->IsKeyPressed(VK_RETURN))
    {
        manager.ChangeState(std::make_unique<GameplayState>(), context);
    }

    if (context.input->IsKeyPressed(VK_ESCAPE))
    {
        *context.running = false;
    }
}

void MenuState::Update(EngineContext & /*context*/, GameStateManager & /*manager*/, float dt)
{
    primitive_.transform.rotation += dt;
}

void MenuState::Render(EngineContext &context)
{
    context.renderer->DrawTestPrimitive(primitive_);
}
