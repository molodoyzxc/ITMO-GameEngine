cmake_minimum_required(VERSION 4.1)
project(Engine)

set(CMAKE_CXX_STANDARD 20)

add_executable(Engine Source/main.cpp
        Source/Core/Application.cpp
        Source/Core/Application.h
        Source/Core/EngineContext.cpp
        Source/Core/EngineContext.h
        Source/Core/Logger.cpp
        Source/Core/Logger.h
        Source/Core/Timer.cpp
        Source/Core/Timer.h
        Source/Core/Config.cpp
        Source/Core/Config.h
        Source/Window/IWindow.h
        Source/Window/Win32Window.cpp
        Source/Window/Win32Window.h
        Source/Input/InputSystem.cpp
        Source/Input/InputSystem.h
        Source/Input/InputState.h
        Source/Render/IRenderAdapter.h
        Source/Render/RenderFactory.cpp
        Source/Render/RenderFactory.h
        Source/State/IGameState.h
        Source/State/GameStateManager.cpp
        Source/State/GameStateManager.h
        Source/State/GameplayState.cpp
        Source/State/GameplayState.h
        Source/State/MenuState.cpp
        Source/State/MenuState.h
        Source/Scene/Transform2D.h
        Source/Scene/TestPrimitive.h
        Source/Utils/Types.h
        Source/Utils/MathUtils.h
        Source/Render/DX12/DX12RenderAdapter.cpp
        Source/Render/DX12/DX12RenderAdapter.h
        Source/Render/DX12/DX12Framework.cpp
        Source/Render/DX12/DX12Framework.h
        Source/Render/DX12/Pipeline.cpp
        Source/Render/DX12/Pipeline.h)

target_link_libraries(Engine
        d3d12
        dxgi
        dxguid
        d3dcompiler
        dxcapi
)