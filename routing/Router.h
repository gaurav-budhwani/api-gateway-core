#pragma once

#include "../backend/BackendService.h"
#include "../core/Request.h"
#include <map>
#include <memory>
#include <string>

class Router {
public:
  void addRoute(HttpMethod method, const std::string &pathPrefix,
                std::shared_ptr<BackendService> service);
  std::shared_ptr<BackendService> route(const Request &request) const;

private:
  // Simple routing based on prefix match
  // Key: pair<Method, PathPrefix>
  std::map<std::pair<HttpMethod, std::string>, std::shared_ptr<BackendService>>
      routes_;
};
