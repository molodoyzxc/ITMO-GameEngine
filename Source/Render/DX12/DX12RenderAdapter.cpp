#include "DX12RenderAdapter.h"

#include <windows.h>
#include <stdexcept>

#include "DX12Framework.h"
#include "Pipeline.h"

DX12RenderAdapter::~DX12RenderAdapter()
{
    Shutdown();
}

bool DX12RenderAdapter::Initialize(void *nativeWindowHandle, uint32_t width, uint32_t height)
{
    if (m_initialized)
    {
        return true;
    }

    if (nativeWindowHandle == nullptr)
    {
        return false;
    }

    try
    {
        HWND hwnd = static_cast<HWND>(nativeWindowHandle);

        m_framework = std::make_unique<DX12Framework>(hwnd, static_cast<UINT>(width), static_cast<UINT>(height));
        m_framework->Init();

        m_pipeline = std::make_unique<Pipeline>(*m_framework);
        m_pipeline->Init();

        m_initialized = true;
        return true;
    }
    catch (...)
    {
        m_pipeline.reset();
        m_framework.reset();
        m_initialized = false;
        return false;
    }
}

void DX12RenderAdapter::Shutdown()
{
    if (!m_initialized)
    {
        return;
    }

    if (m_framework)
    {
        m_framework->WaitForGpu();
    }

    m_pipeline.reset();
    m_framework.reset();
    m_initialized = false;
}

void DX12RenderAdapter::BeginFrame(const float clearColor[4])
{
    if (!m_initialized)
    {
        throw std::runtime_error("DX12RenderAdapter::BeginFrame called before Initialize");
    }

    m_framework->BeginFrame();
    m_framework->ClearColorAndDepthBuffer(const_cast<float *>(clearColor));
    m_framework->SetViewportAndScissors();
    m_framework->SetRootSignatureAndPSO(
        m_pipeline->GetRootSignature(),
        m_pipeline->GetPSO()
    );
}

void DX12RenderAdapter::DrawTestPrimitive(const TestPrimitive &primitive)
{
    if (!m_initialized)
    {
        throw std::runtime_error("DX12RenderAdapter::DrawTestPrimitive called before Initialize");
    }

    (void) primitive;
}

void DX12RenderAdapter::EndFrame()
{
    if (!m_initialized)
    {
        throw std::runtime_error("DX12RenderAdapter::EndFrame called before Initialize");
    }

    m_framework->EndFrame();
}

void DX12RenderAdapter::Resize(uint32_t width, uint32_t height)
{
    if (!m_initialized)
    {
        return;
    }

    m_framework->Resize(static_cast<UINT>(width), static_cast<UINT>(height));
}

DX12Framework &DX12RenderAdapter::GetFramework()
{
    if (!m_framework)
    {
        throw std::runtime_error("DX12RenderAdapter::GetFramework called before Initialize");
    }

    return *m_framework;
}

const DX12Framework &DX12RenderAdapter::GetFramework() const
{
    if (!m_framework)
    {
        throw std::runtime_error("DX12RenderAdapter::GetFramework called before Initialize");
    }

    return *m_framework;
}

Pipeline &DX12RenderAdapter::GetPipeline()
{
    if (!m_pipeline)
    {
        throw std::runtime_error("DX12RenderAdapter::GetPipeline called before Initialize");
    }

    return *m_pipeline;
}

const Pipeline &DX12RenderAdapter::GetPipeline() const
{
    if (!m_pipeline)
    {
        throw std::runtime_error("DX12RenderAdapter::GetPipeline called before Initialize");
    }

    return *m_pipeline;
}
