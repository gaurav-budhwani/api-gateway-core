#pragma once

#include <string>
#include <unordered_map>
#include <iostream>

enum class HttpMethod {
    GET,
    POST,
    PUT,
    DELETE,
    PATCH
};

struct HttpMethodHelper {
    static std::string toString(HttpMethod method) {
        switch (method) {
            case HttpMethod::GET: return "GET";
            case HttpMethod::POST: return "POST";
            case HttpMethod::PUT: return "PUT";
            case HttpMethod::DELETE: return "DELETE";
            case HttpMethod::PATCH: return "PATCH";
            default: return "UNKNOWN";
        }
    }
};

class Request {
public:
    Request(HttpMethod method, std::string path, 
            std::unordered_map<std::string, std::string> headers,
            std::string body, std::string clientId)
        : method_(method), path_(std::move(path)), 
          headers_(std::move(headers)), body_(std::move(body)),
          clientId_(std::move(clientId)) {}

    HttpMethod getMethod() const { return method_; }
    const std::string& getPath() const { return path_; }
    const std::unordered_map<std::string, std::string>& getHeaders() const { return headers_; }
    const std::string& getBody() const { return body_; }
    const std::string& getClientId() const { return clientId_; }

    std::string getHeader(const std::string& key) const {
        auto it = headers_.find(key);
        if (it != headers_.end()) {
            return it->second;
        }
        return "";
    }

private:
    const HttpMethod method_;
    const std::string path_;
    const std::unordered_map<std::string, std::string> headers_;
    const std::string body_;
    const std::string clientId_;
};
