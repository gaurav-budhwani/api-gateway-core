#include "Router.h"

void Router::addRoute(HttpMethod method, const std::string &pathPrefix,
                      std::shared_ptr<BackendService> service) {
  routes_[{method, pathPrefix}] = service;
}

std::shared_ptr<BackendService> Router::route(const Request &request) const {
  // Simple longest prefix match could be better, but
  // for simplicity, we'll check exact prefix match or
  // iterate to find best match. Iterating over map to find matching prefix.

  for (const auto &entry : routes_) {
    const auto &key = entry.first;
    if (key.first == request.getMethod()) {
      if (request.getPath().find(key.second) == 0) { // Starts with
        return entry.second;
      }
    }
  }
  return nullptr;
}
