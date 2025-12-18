#pragma once

#include "../core/Middleware.h"
#include <chrono>
#include <mutex>
#include <unordered_map>

class RateLimitMiddleware : public Middleware {
public:
  RateLimitMiddleware(int limitPerMinute) : limit_(limitPerMinute) {}

  Response handle(const Request &request, RequestContext &context,
                  std::function<Response()> next) override {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string clientId = request.getClientId();
    auto now = std::chrono::steady_clock::now();

    // Clean up old entries (lazy cleanup for simplicity)
    // In a real system, might use a background thread or more efficient struct

    auto &history = requests_[clientId];
    // Remove requests older than 1 minute
    while (!history.empty() && std::chrono::duration_cast<std::chrono::minutes>(
                                   now - history.front())
                                       .count() >= 1) {
      history.pop_front();
    }

    if (history.size() >= limit_) {
      return Response::tooManyRequests();
    }

    history.push_back(now);
    return next();
  }

private:
  int limit_;
  std::mutex mutex_;
  // ClientID -> List of timestamps
  std::unordered_map<std::string,
                     std::deque<std::chrono::steady_clock::time_point>>
      requests_;
};
