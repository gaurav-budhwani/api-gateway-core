#pragma once

#include "../core/Middleware.h"

class AuthMiddleware : public Middleware {
public:
  Response handle(const Request &request, RequestContext &context,
                  std::function<Response()> next) override {
    std::string authHeader = request.getHeader("Authorization");
    if (authHeader.empty()) {
      return Response::unauthorized();
    }

    // Mock token validation: "Bearer valid_token"
    if (authHeader == "Bearer valid_token") {
      context.setUserId("user_123");
      return next();
    } else {
      return Response::unauthorized();
    }
  }
};
