#pragma once

#include <memory>
#include <string>

class Logger;
class IRenderAdapter;

class RenderFactory
{
public:
    static std::unique_ptr<IRenderAdapter> CreateRenderer(const std::string &type, Logger &logger);
};
