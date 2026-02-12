#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#include <string>
#include <unordered_map>

class HttpRequest {
public:
    enum class Method {
        GET,
        POST, // Placeholder
        UNKNOWN
    };

    HttpRequest(const std::string& rawRequest);

    Method getMethod() const;
    std::string getPath() const;
    std::string getHeader(const std::string& key) const;

private:
    Method method_;
    std::string path_;
    std::string version_;
    std::unordered_map<std::string, std::string> headers_;
    std::string body_;

    void parse(const std::string& rawRequest);
    Method stringToMethod(const std::string& s);
};

#endif // HTTP_REQUEST_H
