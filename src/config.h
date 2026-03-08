#pragma once
#include <string>

// Holds all server configuration in one place
struct Config {
    int         port       = 8080;
    int         threads    = 8;
    std::string wwwRoot    = "www";
    std::string logFile    = "server.log";

    // Load from config.txt, use defaults if file missing
    static Config load(const std::string& filepath);

    void print() const;
};