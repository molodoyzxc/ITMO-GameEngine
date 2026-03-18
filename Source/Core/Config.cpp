#include "Config.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace
{
    std::string ReadAllText(const std::string &path)
    {
        std::ifstream file(path, std::ios::in | std::ios::binary);
        if (!file.is_open())
        {
            return {};
        }

        std::ostringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    std::string RemoveSpaces(const std::string &input)
    {
        std::string result;
        result.reserve(input.size());

        for (char ch: input)
        {
            if (!std::isspace(static_cast<unsigned char>(ch)))
            {
                result.push_back(ch);
            }
        }

        return result;
    }
}

EngineConfig Config::LoadFromFile(const std::string &path)
{
    EngineConfig cfg{};

    const std::string raw = ReadAllText(path);
    if (raw.empty())
    {
        return cfg;
    }

    const std::string text = RemoveSpaces(raw);

    cfg.windowWidth = ExtractInt(text, "windowWidth", cfg.windowWidth);
    cfg.windowHeight = ExtractInt(text, "windowHeight", cfg.windowHeight);

    const std::string title = ExtractString(text, "windowTitle", "Engine Lab 1");
    cfg.windowTitle = ToWide(title);

    cfg.renderer = ExtractString(text, "renderer", cfg.renderer);

    const float defaultColor[4] = {
        cfg.clearColor[0],
        cfg.clearColor[1],
        cfg.clearColor[2],
        cfg.clearColor[3]
    };
    ExtractFloatArray4(text, "clearColor", cfg.clearColor, defaultColor);

    return cfg;
}

int Config::ExtractInt(const std::string &text, const std::string &key, int defaultValue)
{
    const std::string pattern = "\"" + key + "\":";
    const size_t pos = text.find(pattern);
    if (pos == std::string::npos)
    {
        return defaultValue;
    }

    const size_t valueStart = pos + pattern.size();
    size_t valueEnd = valueStart;

    while (valueEnd < text.size() && (std::isdigit(static_cast<unsigned char>(text[valueEnd])) || text[valueEnd] ==
                                      '-'))
    {
        ++valueEnd;
    }

    if (valueEnd == valueStart)
    {
        return defaultValue;
    }

    try
    {
        return std::stoi(text.substr(valueStart, valueEnd - valueStart));
    }
    catch (...)
    {
        return defaultValue;
    }
}

std::string Config::ExtractString(const std::string &text, const std::string &key, const std::string &defaultValue)
{
    const std::string pattern = "\"" + key + "\":\"";
    const size_t pos = text.find(pattern);
    if (pos == std::string::npos)
    {
        return defaultValue;
    }

    const size_t valueStart = pos + pattern.size();
    const size_t valueEnd = text.find('"', valueStart);
    if (valueEnd == std::string::npos)
    {
        return defaultValue;
    }

    return text.substr(valueStart, valueEnd - valueStart);
}

void Config::ExtractFloatArray4(const std::string &text, const std::string &key, float outValues[4],
                                const float defaultValues[4])
{
    const std::string pattern = "\"" + key + "\":[";
    const size_t pos = text.find(pattern);
    if (pos == std::string::npos)
    {
        for (int i = 0; i < 4; ++i)
        {
            outValues[i] = defaultValues[i];
        }
        return;
    }

    const size_t valueStart = pos + pattern.size();
    const size_t valueEnd = text.find(']', valueStart);
    if (valueEnd == std::string::npos)
    {
        for (int i = 0; i < 4; ++i)
        {
            outValues[i] = defaultValues[i];
        }
        return;
    }

    std::string arrayText = text.substr(valueStart, valueEnd - valueStart);
    std::replace(arrayText.begin(), arrayText.end(), ',', ' ');

    std::istringstream iss(arrayText);
    for (int i = 0; i < 4; ++i)
    {
        if (!(iss >> outValues[i]))
        {
            outValues[i] = defaultValues[i];
        }
    }
}

std::wstring Config::ToWide(const std::string &value)
{
    return std::wstring(value.begin(), value.end());
}
