#include "Utils/Logger.hpp"
#include <chrono>
#include <iomanip>
#include <ctime>

namespace MetaForge {

LogLevel Logger::s_logLevel = LogLevel::Info;
std::mutex Logger::s_mutex;
std::ofstream Logger::s_logFile;

void Logger::initialize(LogLevel level) {
    s_logLevel = level;
    s_logFile.open("metforge.log", std::ios::out | std::ios::app);
    
    if (s_logFile.is_open()) {
        s_logFile << "\n=== MetaForge Engine Log Started ===\n";
        s_logFile << "Timestamp: " << getTimestamp() << "\n\n";
    }
    
    info("Logger initialized. Log level: {}", levelToString(level));
}

void Logger::shutdown() {
    if (s_logFile.is_open()) {
        s_logFile << "\n=== MetaForge Engine Log Ended ===\n";
        s_logFile.close();
    }
}

void Logger::setLogLevel(LogLevel level) {
    s_logLevel = level;
}

LogLevel Logger::getLogLevel() {
    return s_logLevel;
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Trace: return "TRACE";
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info:  return "INFO";
        case LogLevel::Warn:  return "WARN";
        case LogLevel::Error: return "ERROR";
        case LogLevel::Fatal: return "FATAL";
        default: return "UNKNOWN";
    }
}

std::string Logger::getTimestamp() {
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

} // namespace MetaForge
