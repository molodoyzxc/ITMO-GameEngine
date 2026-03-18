#include "GameStateManager.h"

#include "IGameState.h"
#include "../Core/EngineContext.h"

void GameStateManager::ChangeState(std::unique_ptr<IGameState> newState, EngineContext &context)
{
    if (currentState_)
    {
        currentState_->OnExit(context);
    }

    currentState_ = std::move(newState);

    if (currentState_)
    {
        currentState_->OnEnter(context);
    }
}

void GameStateManager::HandleInput(EngineContext &context, float dt)
{
    if (currentState_)
    {
        currentState_->HandleInput(context, *this, dt);
    }
}

void GameStateManager::Update(EngineContext &context, float dt)
{
    if (currentState_)
    {
        currentState_->Update(context, *this, dt);
    }
}

void GameStateManager::Render(EngineContext &context)
{
    if (currentState_)
    {
        currentState_->Render(context);
    }
}

void GameStateManager::Clear(EngineContext &context)
{
    if (currentState_)
    {
        currentState_->OnExit(context);
        currentState_.reset();
    }
}
