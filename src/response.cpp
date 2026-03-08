#include "response.h"
#include "file_handler.h"
#include <sstream>

// Build raw HTTP response string 
std::string makeHttpResponse(int statusCode,
                             const std::string& statusText,
                             const std::string& contentType,
                             const std::string& body) {
    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n";
    response << "Content-Type: "   << contentType  << "\r\n";
    response << "Content-Length: " << body.size()  << "\r\n";
    response << "Connection: close\r\n";
    response << "\r\n";
    response << body;
    return response.str();
}

// Route request to correct response 
std::string buildResponse(const HttpRequest& req) {

    if (req.method != "GET") {
        return makeHttpResponse(405, "Method Not Allowed",
                                "text/html",
                                "<h1>405 Method Not Allowed</h1>");
    }

    if (req.path == "/health") {
        return makeHttpResponse(200, "OK",
                                "application/json",
                                "{\"status\":\"ok\"}");
    }

    FileResult file = readStaticFile(req.path);
    if (file.found) {
        return makeHttpResponse(200, "OK", file.mimeType, file.content);
    }

    FileResult notFoundPage = readStaticFile("/404.html");
    std::string body = notFoundPage.found
        ? notFoundPage.content
        : "<html><body><h1>404 - Not Found</h1></body></html>";

    return makeHttpResponse(404, "Not Found", "text/html", body);
}