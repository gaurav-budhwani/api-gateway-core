#pragma once

#include "../core/Middleware.h"
#include <iostream>
#include <mutex>
#include <string>

class LoggingMiddleware : public Middleware {
public:
  Response handle(const Request &request, RequestContext &context,
                  std::function<Response()> next) override {
    // Pre-processing
    log("[LOG] Incoming request: " + request.getPath());

    Response response = next();

    // Post-processing
    log("[LOG] Request completed in " +
        std::to_string(context.getElapsedTimeUs()) + "us with status " +
        std::to_string(response.getStatusCode()));

    return response;
  }

private:
  void log(const std::string &msg) {
    static std::mutex log_mutex;
    std::lock_guard<std::mutex> lock(log_mutex);
    std::cout << msg << std::endl;
  }
};
