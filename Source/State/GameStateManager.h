#pragma once

#include <memory>

class EngineContext;
class IGameState;

class GameStateManager
{
public:
    void ChangeState(std::unique_ptr<IGameState> newState, EngineContext &context);

    void HandleInput(EngineContext &context, float dt);

    void Update(EngineContext &context, float dt);

    void Render(EngineContext &context);

    void Clear(EngineContext &context);

private:
    std::unique_ptr<IGameState> currentState_;
};
