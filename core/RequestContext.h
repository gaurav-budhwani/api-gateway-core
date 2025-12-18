#pragma once

#include <chrono>
#include <optional>
#include <string>

class RequestContext {
public:
  RequestContext() : startTime_(std::chrono::steady_clock::now()) {}

  void setUserId(const std::string &userId) { userId_ = userId; }

  std::optional<std::string> getUserId() const { return userId_; }

  long long getElapsedTimeUs() const {
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now -
                                                                 startTime_)
        .count();
  }

  // Add other context data as needed

private:
  std::chrono::steady_clock::time_point startTime_;
  std::optional<std::string> userId_;
};
