#include "logger.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

static std::string getTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

Logger::Logger() {
    logFile.open("server.log", std::ios::app);
}

Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

void Logger::log(const std::string& level,
                 const std::string& message,
                 LogLevel msgLevel) {

    // Skip if message level is above current level
    if (msgLevel > currentLevel) return;

    std::string line = "[" + getTimestamp() + "] "
                     + "[" + level + "] "
                     + message;

    std::unique_lock<std::mutex> lock(logMutex);

    // Only print to console if level is INFO or below
    if (currentLevel >= LogLevel::INFO) {
        std::cout << line << "\n";
    }

    // Always write to log file regardless
    if (logFile.is_open()) {
        logFile << line << "\n";
        logFile.flush();
    }
}