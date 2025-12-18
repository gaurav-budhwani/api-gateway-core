#pragma once

#include <string>
#include <unordered_map>
#include <utility>

class Response {
public:
  Response(int statusCode, std::string body = "",
           std::unordered_map<std::string, std::string> headers = {})
      : statusCode_(statusCode), body_(std::move(body)),
        headers_(std::move(headers)) {}

  int getStatusCode() const { return statusCode_; }
  const std::string &getBody() const { return body_; }
  const std::unordered_map<std::string, std::string> &getHeaders() const {
    return headers_;
  }

  void addHeader(const std::string &key, const std::string &value) {
    headers_[key] = value;
  }

  // Factory methods
  static Response unauthorized() { return Response(401, "Unauthorized"); }

  static Response tooManyRequests() {
    return Response(429, "Too Many Requests");
  }

  static Response notFound() { return Response(404, "Not Found"); }

  static Response internalError() {
    return Response(500, "Internal Server Error");
  }

  static Response ok(std::string body) {
    return Response(200, std::move(body));
  }

private:
  int statusCode_;
  std::string body_;
  std::unordered_map<std::string, std::string> headers_;
};
