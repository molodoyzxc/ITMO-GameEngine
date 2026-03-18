#pragma once

#include <wrl.h>
#include <d3d12.h>
#include <dxcapi.h>

class DX12Framework;
using Microsoft::WRL::ComPtr;

class Pipeline
{
public:
    explicit Pipeline(DX12Framework& framework);
    ~Pipeline() = default;

    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    void Init();

    ID3D12RootSignature* GetRootSignature() const { return m_rootSignature.Get(); }
    ID3D12PipelineState* GetPSO() const { return m_pso.Get(); }

private:
    DX12Framework& m_framework;

    ComPtr<ID3D12RootSignature> m_rootSignature;
    ComPtr<ID3D12PipelineState> m_pso;

    void Compile(LPCWSTR file, LPCWSTR entry, LPCWSTR target, ComPtr<IDxcBlob>& outBlob);
};