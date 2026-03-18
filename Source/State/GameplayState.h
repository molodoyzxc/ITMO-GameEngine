#pragma once

#include "IGameState.h"
#include "../Scene/TestPrimitive.h"

class GameplayState final : public IGameState
{
public:
    void OnEnter(EngineContext &context) override;

    void OnExit(EngineContext &context) override;

    void HandleInput(EngineContext &context, GameStateManager &manager, float dt) override;

    void Update(EngineContext &context, GameStateManager &manager, float dt) override;

    void Render(EngineContext &context) override;

private:
    TestPrimitive primitive_{};
    float moveSpeed_ = 0.8f;
    float scaleSpeed_ = 0.8f;
    float rotationSpeed_ = 2.5f;
};
