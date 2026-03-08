#pragma once
#include <string>
#include <map>

// Holds everything we parse from the browser's raw request
struct HttpRequest {
    std::string method;   // GET, POST, etc.
    std::string path;     // /index.html, /about, etc.
    std::string version;  // HTTP/1.1

    // Headers like "Host", "Accept", "Content-Type"
    std::map<std::string, std::string> headers;

    std::string body;     // Only used for POST requests
    bool valid = false;   // Was parsing successful?
};

// Takes raw text from recv() and returns a parsed HttpRequest
HttpRequest parseRequest(const std::string& rawRequest);