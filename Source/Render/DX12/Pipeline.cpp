#include "Pipeline.h"
#include "DX12Framework.h"
#include "d3dx12.h"

#include <stdexcept>
#include <windows.h>

#pragma comment(lib, "dxcompiler.lib")

namespace
{
    inline void ThrowIfFailed(HRESULT hr)
    {
        if (FAILED(hr))
            throw std::runtime_error("HRESULT failed");
    }
}

Pipeline::Pipeline(DX12Framework& framework)
    : m_framework(framework)
{
}

void Pipeline::Init()
{
    ComPtr<IDxcBlob> vsBlob;
    ComPtr<IDxcBlob> psBlob;

    Compile(L"../../../Shaders/Shaders.hlsl", L"VSMain", L"vs_6_5", vsBlob);
    Compile(L"../../../Shaders/Shaders.hlsl", L"PSMain", L"ps_6_5", psBlob);

    D3D12_INPUT_ELEMENT_DESC inputLayout[] =
    {
        {
            "POSITION",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            0,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        },
        {
            "NORMAL",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            12,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        },
        {
            "TEXCOORD",
            0,
            DXGI_FORMAT_R32G32_FLOAT,
            0,
            24,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
            0
        }
    };

    {
        CD3DX12_ROOT_PARAMETER params[2] = {};
        params[0].InitAsConstantBufferView(0, 0, D3D12_SHADER_VISIBILITY_VERTEX);
        params[1].InitAsConstantBufferView(1, 0, D3D12_SHADER_VISIBILITY_PIXEL);

        CD3DX12_ROOT_SIGNATURE_DESC rsDesc(
            _countof(params),
            params,
            0,
            nullptr,
            D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT
        );

        ComPtr<ID3DBlob> signature;
        ComPtr<ID3DBlob> error;

        ThrowIfFailed(D3D12SerializeRootSignature(
            &rsDesc,
            D3D_ROOT_SIGNATURE_VERSION_1,
            &signature,
            &error
        ));

        ThrowIfFailed(m_framework.GetDevice()->CreateRootSignature(
            0,
            signature->GetBufferPointer(),
            signature->GetBufferSize(),
            IID_PPV_ARGS(&m_rootSignature)
        ));
    }

    {
        D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
        psoDesc.InputLayout = {inputLayout, _countof(inputLayout)};
        psoDesc.pRootSignature = m_rootSignature.Get();
        psoDesc.VS = {vsBlob->GetBufferPointer(), vsBlob->GetBufferSize()};
        psoDesc.PS = {psBlob->GetBufferPointer(), psBlob->GetBufferSize()};
        psoDesc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
        psoDesc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
        psoDesc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
        psoDesc.SampleMask = UINT_MAX;
        psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        psoDesc.NumRenderTargets = 1;
        psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
        psoDesc.DSVFormat = DXGI_FORMAT_D32_FLOAT;
        psoDesc.SampleDesc.Count = 1;

        ThrowIfFailed(m_framework.GetDevice()->CreateGraphicsPipelineState(
            &psoDesc,
            IID_PPV_ARGS(&m_pso)
        ));
    }
}

void Pipeline::Compile(LPCWSTR file, LPCWSTR entry, LPCWSTR target, ComPtr<IDxcBlob> &outBlob)
{
    ComPtr<IDxcLibrary> library;
    ComPtr<IDxcCompiler> compiler;

    ThrowIfFailed(DxcCreateInstance(CLSID_DxcLibrary, IID_PPV_ARGS(&library)));
    ThrowIfFailed(DxcCreateInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&compiler)));

    ComPtr<IDxcBlobEncoding> source;
    ThrowIfFailed(library->CreateBlobFromFile(file, nullptr, &source));

    LPCWSTR args[] =
    {
        L"-HV",
        L"2021"
    };

    ComPtr<IDxcOperationResult> result;
    ThrowIfFailed(compiler->Compile(
        source.Get(),
        file,
        entry,
        target,
        args,
        _countof(args),
        nullptr,
        0,
        nullptr,
        &result
    ));

    HRESULT hr = S_OK;
    ThrowIfFailed(result->GetStatus(&hr));

    if (FAILED(hr))
    {
        ComPtr<IDxcBlobEncoding> errors;
        result->GetErrorBuffer(&errors);

        if (errors)
        {
            OutputDebugStringA(reinterpret_cast<const char *>(errors->GetBufferPointer()));
        }

        throw std::runtime_error("DXC compile failed");
    }

    ThrowIfFailed(result->GetResult(&outBlob));
}
