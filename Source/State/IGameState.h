#pragma once

class EngineContext;
class GameStateManager;

class IGameState
{
public:
    virtual ~IGameState() = default;

    virtual void OnEnter(EngineContext &context) = 0;

    virtual void OnExit(EngineContext &context) = 0;

    virtual void HandleInput(EngineContext &context, GameStateManager &manager, float dt) = 0;

    virtual void Update(EngineContext &context, GameStateManager &manager, float dt) = 0;

    virtual void Render(EngineContext &context) = 0;
};
