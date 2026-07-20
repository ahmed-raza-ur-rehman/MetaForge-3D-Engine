#pragma once

#include "Core/Types.hpp"
#include <string>
#include <mutex>
#include <fstream>
#include <sstream>
#include <iostream>
#include <fmt/format.h>

namespace MetaForge {

enum class LogLevel {
    Trace = 0,
    Debug = 1,
    Info = 2,
    Warn = 3,
    Error = 4,
    Fatal = 5
};

class Logger {
public:
    static void initialize(LogLevel level = LogLevel::Info);
    static void shutdown();

    static void setLogLevel(LogLevel level);
    [[nodiscard]] static LogLevel getLogLevel();

    template<typename... Args>
    static void trace(const std::string& format, Args&&... args) {
        log(LogLevel::Trace, format, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void debug(const std::string& format, Args&&... args) {
        log(LogLevel::Debug, format, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void info(const std::string& format, Args&&... args) {
        log(LogLevel::Info, format, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void warn(const std::string& format, Args&&... args) {
        log(LogLevel::Warn, format, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void error(const std::string& format, Args&&... args) {
        log(LogLevel::Error, format, std::forward<Args>(args)...);
    }

    template<typename... Args>
    static void fatal(const std::string& format, Args&&... args) {
        log(LogLevel::Fatal, format, std::forward<Args>(args)...);
    }

private:
    static std::string levelToString(LogLevel level);
    static std::string getTimestamp();

    template<typename... Args>
    static void log(LogLevel level, const std::string& format, Args&&... args) {
        if (level < s_logLevel) return;

        std::lock_guard<std::mutex> lock(s_mutex);

        std::string message = fmt::format(format, std::forward<Args>(args)...);
        std::string output = fmt::format("[{}] [{}] {}", 
            getTimestamp(), 
            levelToString(level), 
            message);

        std::cout << output << std::endl;

        if (s_logFile.is_open()) {
            s_logFile << output << std::endl;
        }

        if (level == LogLevel::Fatal) {
            shutdown();
            std::abort();
        }
    }

    static LogLevel s_logLevel;
    static std::mutex s_mutex;
    static std::ofstream s_logFile;
};

} // namespace MetaForge
