#pragma once

#include "../IRenderAdapter.h"
#include <cstdint>
#include <memory>
#include "DX12Framework.h"
#include "Pipeline.h"

class DX12RenderAdapter : public IRenderAdapter
{
public:
    DX12RenderAdapter() = default;

    ~DX12RenderAdapter();

    DX12RenderAdapter(const DX12RenderAdapter &) = delete;

    DX12RenderAdapter &operator=(const DX12RenderAdapter &) = delete;

    bool Initialize(void *nativeWindowHandle, uint32_t width, uint32_t height) override;

    void Shutdown() override;

    void BeginFrame(const float clearColor[4]) override;

    void DrawTestPrimitive(const TestPrimitive &primitive) override;

    void EndFrame() override;

    void Resize(uint32_t width, uint32_t height) override;

    bool IsInitialized() const
    {
        return m_initialized;
    }

    DX12Framework &GetFramework();

    const DX12Framework &GetFramework() const;

    Pipeline &GetPipeline();

    const Pipeline &GetPipeline() const;

private:
    std::unique_ptr<DX12Framework> m_framework;
    std::unique_ptr<Pipeline> m_pipeline;
    bool m_initialized = false;
};
