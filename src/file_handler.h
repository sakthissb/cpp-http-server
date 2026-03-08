#pragma once
#include <string>
#include <unordered_map>

struct FileResult {
    bool        found    = false;
    std::string content  = "";
    std::string mimeType = "text/plain";
};

// Call once at startup to load all files into memory
void preloadFiles(const std::string& wwwRoot);

FileResult readStaticFile(const std::string& urlPath);
std::string getMimeType(const std::string& extension);