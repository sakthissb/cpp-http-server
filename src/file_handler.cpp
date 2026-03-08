#include "file_handler.h"
#include <fstream>
#include <iostream>
#include <map>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

// In-memory file cache
// Loaded once at startup, never touched disk again
static std::unordered_map<std::string, FileResult> fileCache;

std::string getMimeType(const std::string& ext) {
    static const std::map<std::string, std::string> mimeTypes = {
        { ".html", "text/html"              },
        { ".css",  "text/css"               },
        { ".js",   "application/javascript" },
        { ".json", "application/json"       },
        { ".png",  "image/png"              },
        { ".jpg",  "image/jpeg"             },
        { ".jpeg", "image/jpeg"             },
        { ".ico",  "image/x-icon"           },
        { ".txt",  "text/plain"             },
        { ".svg",  "image/svg+xml"          }
    };
    auto it = mimeTypes.find(ext);
    return it != mimeTypes.end() ? it->second : "application/octet-stream";
}

// Preload all files from www/ into memory
void preloadFiles(const std::string& wwwRoot) {
    if (!fs::exists(wwwRoot)) {
        std::cerr << "  [WARN] www/ folder not found: " << wwwRoot << "\n";
        return;
    }

    for (auto& entry : fs::recursive_directory_iterator(wwwRoot)) {
        if (!entry.is_regular_file()) continue;

        std::ifstream file(entry.path(), std::ios::binary);
        if (!file.is_open()) continue;

        std::istreambuf_iterator<char> begin(file), end;
        std::string content(begin, end);

        std::string urlPath = entry.path().string();
        urlPath = urlPath.substr(wwwRoot.size());
        std::replace(urlPath.begin(), urlPath.end(), '\\', '/');
        if (urlPath[0] != '/') urlPath = "/" + urlPath;

        std::string ext = entry.path().extension().string();

        FileResult result;
        result.found    = true;
        result.content  = std::move(content);
        result.mimeType = getMimeType(ext);

        fileCache[urlPath] = std::move(result);
        std::cout << "  [CACHE] Loaded: " << urlPath
                  << " (" << fileCache[urlPath].content.size()
                  << " bytes)\n";
    }

    std::cout << "  [CACHE] " << fileCache.size()
              << " files preloaded into memory\n\n";
}

FileResult readStaticFile(const std::string& urlPath) {
    std::string path = (urlPath == "/" || urlPath.empty())
                       ? "/index.html"
                       : urlPath;

    auto it = fileCache.find(path);
    if (it != fileCache.end()) {
        return it->second;          // instant memory lookup
    }

    return FileResult{};            // not found
}