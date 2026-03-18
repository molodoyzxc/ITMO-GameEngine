#pragma once

#include <fstream>
#include <mutex>
#include <string>

enum class LogLevel
{
    Info,
    Warning,
    Error
};

class Logger
{
public:
    Logger() = default;

    ~Logger();

    bool Initialize(const std::string &filePath);

    void Shutdown();

    void Log(LogLevel level, const std::string &message);

    void Info(const std::string &message);

    void Warning(const std::string &message);

    void Error(const std::string &message);

private:
    std::string GetTimestamp() const;

    std::string LevelToString(LogLevel level) const;

private:
    std::ofstream file_;
    std::mutex mutex_;
    bool initialized_ = false;
};
