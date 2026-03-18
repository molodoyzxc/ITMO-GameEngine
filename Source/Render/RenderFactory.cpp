#include "RenderFactory.h"

#include "IRenderAdapter.h"
#include "DX12/DX12RenderAdapter.h"
#include "../Core/Logger.h"

std::unique_ptr<IRenderAdapter> RenderFactory::CreateRenderer(const std::string &type, Logger &logger)
{
    if (type == "dx12" || type == "DX12" || type == "directx12")
    {
        return std::make_unique<DX12RenderAdapter>();
    }

    logger.Error("Unknown renderer type: " + type);
    return nullptr;
}
