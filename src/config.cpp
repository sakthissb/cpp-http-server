#include "config.h"
#include <fstream>
#include <iostream>

Config Config::load(const std::string& filepath) {
    Config cfg;
    std::ifstream file(filepath);

    if (!file.is_open()) {
        std::cout << "  config.txt not found, using defaults\n";
        return cfg;
    }

    // Safe trim lambda
    auto trim = [](std::string s) -> std::string {
        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end   = s.find_last_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        return s.substr(start, end - start + 1);
    };

    std::string line;
    while (std::getline(file, line)) {
        // Skip comments and empty lines
        if (line.empty() || line[0] == '#') continue;

        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key   = trim(line.substr(0, eq));
        std::string value = trim(line.substr(eq + 1));

        // Skip if either is empty after trimming
        if (key.empty() || value.empty()) continue;

        if      (key == "port")    cfg.port    = std::stoi(value);
        else if (key == "threads") cfg.threads = std::stoi(value);
        else if (key == "wwwRoot") cfg.wwwRoot = value;
    }

    return cfg;
}

void Config::print() const {
    std::cout << "  port    = " << port    << "\n"
              << "  threads = " << threads << "\n"
              << "  wwwRoot = " << wwwRoot << "\n";
}