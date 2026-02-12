#ifndef HTTP_RESPONSE_H
#define HTTP_RESPONSE_H

#include <string>
#include <unordered_map>

class HttpResponse {
public:
    enum class Status {
        OK = 200,
        NOT_FOUND = 404,
        INTERNAL_SERVER_ERROR = 500
    };

    HttpResponse(Status status = Status::OK);

    void setStatus(Status status);
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& body);
    void setContentType(const std::string& contentType);

    std::string toString() const;

private:
    Status status_;
    std::unordered_map<std::string, std::string> headers_;
    std::string body_;

    std::string statusToString(Status status) const;
};

#endif // HTTP_RESPONSE_H
