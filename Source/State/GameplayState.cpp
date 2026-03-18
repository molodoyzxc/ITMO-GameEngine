#include "GameplayState.h"

#include <algorithm>
#include <memory>

#include "../Core/EngineContext.h"
#include "../Core/Logger.h"
#include "../Input/InputSystem.h"
#include "../Render/IRenderAdapter.h"
#include "GameStateManager.h"
#include "MenuState.h"

void GameplayState::OnEnter(EngineContext &context)
{
    primitive_.transform.x = 0.0f;
    primitive_.transform.y = 0.0f;
    primitive_.transform.scale = 1.0f;
    primitive_.transform.rotation = 0.0f;

    primitive_.color[0] = 0.2f;
    primitive_.color[1] = 0.9f;
    primitive_.color[2] = 0.4f;
    primitive_.color[3] = 1.0f;

    context.logger->Info("Entered GameplayState arrows move LMB scales RMB rotates Esc returns to menu");
}

void GameplayState::OnExit(EngineContext &context)
{
    context.logger->Info("Exited GameplayState");
}

void GameplayState::HandleInput(EngineContext &context, GameStateManager &manager, float dt)
{
    if (context.input->IsKeyPressed(VK_ESCAPE))
    {
        manager.ChangeState(std::make_unique<MenuState>(), context);
        return;
    }

    if (context.input->IsKeyDown(VK_LEFT))
    {
        primitive_.transform.x -= moveSpeed_ * dt;
    }

    if (context.input->IsKeyDown(VK_RIGHT))
    {
        primitive_.transform.x += moveSpeed_ * dt;
    }

    if (context.input->IsKeyDown(VK_UP))
    {
        primitive_.transform.y += moveSpeed_ * dt;
    }

    if (context.input->IsKeyDown(VK_DOWN))
    {
        primitive_.transform.y -= moveSpeed_ * dt;
    }

    if (context.input->IsLeftMouseDown())
    {
        primitive_.transform.scale += scaleSpeed_ * dt;
    }

    if (context.input->IsRightMouseDown())
    {
        primitive_.transform.rotation += rotationSpeed_ * dt;
    }

    primitive_.transform.scale = std::clamp(primitive_.transform.scale, 0.2f, 3.0f);
}

void GameplayState::Update(EngineContext & /*context*/, GameStateManager & /*manager*/, float /*dt*/)
{
}

void GameplayState::Render(EngineContext &context)
{
    context.renderer->DrawTestPrimitive(primitive_);
}
