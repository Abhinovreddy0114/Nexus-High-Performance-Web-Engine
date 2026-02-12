#include "http_request.h"
#include <sstream>
#include <iostream>
#include <algorithm>

HttpRequest::HttpRequest(const std::string& rawRequest) {
    parse(rawRequest);
}

HttpRequest::Method HttpRequest::getMethod() const {
    return method_;
}

std::string HttpRequest::getPath() const {
    return path_;
}

std::string HttpRequest::getHeader(const std::string& key) const {
    auto it = headers_.find(key);
    if (it != headers_.end()) {
        return it->second;
    }
    return "";
}

void HttpRequest::parse(const std::string& rawRequest) {
    std::istringstream stream(rawRequest);
    std::string line;

    // Parse Request Line
    if (std::getline(stream, line)) {
        // Remove \r if present
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::istringstream lineStream(line);
        std::string methodStr;
        lineStream >> methodStr >> path_ >> version_;
        
        method_ = stringToMethod(methodStr);
        
        // Handle URL decoding if necessary (simple version)
        // For now, assume path is clean
    }

    // Parse Headers
    while (std::getline(stream, line) && line != "\r") {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        if (line.empty()) break;

        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 1);
            
            // Trim whitespace
            value.erase(0, value.find_first_not_of(" \t"));
            
            headers_[key] = value;
        }
    }
}

HttpRequest::Method HttpRequest::stringToMethod(const std::string& s) {
    if (s == "GET") return Method::GET;
    return Method::UNKNOWN;
}
