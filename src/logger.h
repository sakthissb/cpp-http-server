#pragma once
#include <string>
#include <fstream>
#include <mutex>

enum class LogLevel {
    NONE    = 0,   // no output at all   ← use for benchmarking
    ERROR   = 1,   // errors only
    INFO    = 2,   // normal logging     ← use for development
    DEBUG   = 3    // verbose logging
};

class Logger {
public:
    static Logger& instance();

    void setLevel(LogLevel level) { currentLevel = level; }

    void log(const std::string& level,
             const std::string& message,
             LogLevel msgLevel);

    void info (const std::string& msg) {
        log("INFO ", msg, LogLevel::INFO);
    }
    void error(const std::string& msg) {
        log("ERROR", msg, LogLevel::ERROR);
    }
    void debug(const std::string& msg) {
        log("DEBUG", msg, LogLevel::DEBUG);
    }

private:
    Logger();
    std::ofstream logFile;
    std::mutex    logMutex;
    LogLevel      currentLevel = LogLevel::INFO;
};

#define LOG_INFO(msg)  Logger::instance().info(msg)
#define LOG_ERROR(msg) Logger::instance().error(msg)
#define LOG_DEBUG(msg) Logger::instance().debug(msg)