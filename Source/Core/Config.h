#pragma once

#include <string>

struct EngineConfig
{
    int windowWidth = 1280;
    int windowHeight = 720;
    std::wstring windowTitle = L"Engine Lab 1";
    std::string renderer = "dx12";
    float clearColor[4] = {0.08f, 0.12f, 0.18f, 1.0f};
};

class Config
{
public:
    static EngineConfig LoadFromFile(const std::string &path);

private:
    static int ExtractInt(const std::string &text, const std::string &key, int defaultValue);

    static std::string ExtractString(const std::string &text, const std::string &key, const std::string &defaultValue);

    static void ExtractFloatArray4(const std::string &text, const std::string &key, float outValues[4],
                                   const float defaultValues[4]);

    static std::wstring ToWide(const std::string &value);
};
