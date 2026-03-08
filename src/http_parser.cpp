#include "http_parser.h"
#include <sstream>
#include <iostream>

HttpRequest parseRequest(const std::string& rawRequest) {
    HttpRequest req;
    std::istringstream stream(rawRequest);
    std::string line;

    // Parse the Request Line 
    // First line is always: "GET /path HTTP/1.1"
    if (!std::getline(stream, line)) return req;

    // Remove \r if present (HTTP uses \r\n line endings)
    if (!line.empty() && line.back() == '\r')
        line.pop_back();

    std::istringstream requestLine(line);
    requestLine >> req.method >> req.path >> req.version;

    // std::cout << "  Method:  " << req.method  << "\n";
    // std::cout << "  Path:    " << req.path    << "\n";
    // std::cout << "  Version: " << req.version << "\n";

    // Parse Headers
    // Each line after request line is: "HeaderName: HeaderValue"
    // Empty line = end of headers
    while (std::getline(stream, line)) {
        // Remove \r
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        // Empty line = headers are done
        if (line.empty()) break;

        // Split "Host: localhost:8080" into key="Host", value="localhost:8080"
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key   = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 2); // skip ": "
            req.headers[key]  = value;
        }
    }

    // Parse Body (for POST requests) 
    // Everything after the blank line is the body
    std::string bodyLine;
    while (std::getline(stream, bodyLine)) {
        req.body += bodyLine + "\n";
    }

    req.valid = true;
    return req;
}