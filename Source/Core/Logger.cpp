#include "Logger.h"

#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

Logger::~Logger()
{
    Shutdown();
}

bool Logger::Initialize(const std::string &filePath)
{
    std::lock_guard<std::mutex> lock(mutex_);

    file_.open(filePath, std::ios::out | std::ios::trunc);
    initialized_ = file_.is_open();
    return initialized_;
}

void Logger::Shutdown()
{
    std::lock_guard<std::mutex> lock(mutex_);

    if (file_.is_open())
    {
        file_.flush();
        file_.close();
    }

    initialized_ = false;
}

void Logger::Log(LogLevel level, const std::string &message)
{
    std::lock_guard<std::mutex> lock(mutex_);

    const std::string line = "[" + GetTimestamp() + "] [" + LevelToString(level) + "] " + message;

    std::cout << line << std::endl;

    if (initialized_ && file_.is_open())
    {
        file_ << line << std::endl;
    }
}

void Logger::Info(const std::string &message)
{
    Log(LogLevel::Info, message);
}

void Logger::Warning(const std::string &message)
{
    Log(LogLevel::Warning, message);
}

void Logger::Error(const std::string &message)
{
    Log(LogLevel::Error, message);
}

std::string Logger::GetTimestamp() const
{
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localTime = *std::localtime(&time);
#endif

    std::ostringstream oss;
    oss << std::put_time(&localTime, "%H:%M:%S");
    return oss.str();
}

std::string Logger::LevelToString(LogLevel level) const
{
    switch (level)
    {
        case LogLevel::Info:
            return "Info";
        case LogLevel::Warning:
            return "Warning";
        case LogLevel::Error:
            return "Error";
        default:
            return "Unknown";
    }
}
