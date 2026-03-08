#pragma once
#include <string>
#include "http_parser.h"

// Builds a proper HTTP response string to send back to browser
std::string buildResponse(const HttpRequest& req);

// Helper: wrap HTML content in a full HTTP response
std::string makeHttpResponse(int statusCode,
                             const std::string& statusText,
                             const std::string& contentType,
                             const std::string& body);