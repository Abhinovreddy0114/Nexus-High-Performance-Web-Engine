#include "http_response.h"
#include <sstream>

HttpResponse::HttpResponse(Status status) : status_(status) {}

void HttpResponse::setStatus(Status status) {
    status_ = status;
}

void HttpResponse::setHeader(const std::string& key, const std::string& value) {
    headers_[key] = value;
}

void HttpResponse::setBody(const std::string& body) {
    body_ = body;
    setHeader("Content-Length", std::to_string(body.size()));
}

void HttpResponse::setContentType(const std::string& contentType) {
    setHeader("Content-Type", contentType);
}

std::string HttpResponse::toString() const {
    std::ostringstream response;
    
    response << "HTTP/1.1 " << static_cast<int>(status_) << " " 
             << statusToString(status_) << "\r\n";
    
    for (const auto& header : headers_) {
        response << header.first << ": " << header.second << "\r\n";
    }
    
    response << "\r\n"; // End of headers
    response << body_;
    
    return response.str();
}

std::string HttpResponse::statusToString(Status status) const {
    switch (status) {
        case Status::OK: return "OK";
        case Status::NOT_FOUND: return "Not Found";
        case Status::INTERNAL_SERVER_ERROR: return "Internal Server Error";
        default: return "Unknown";
    }
}
