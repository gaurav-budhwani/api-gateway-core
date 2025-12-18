#pragma once

#include "../routing/Router.h"
#include "Middleware.h"
#include "Request.h"
#include "Response.h"
#include <memory>
#include <vector>

class ApiGateway {
public:
  void addMiddleware(std::shared_ptr<Middleware> middleware);
  void setRouter(std::unique_ptr<Router> router);

  Response processRequest(const Request &request);

private:
  std::vector<std::shared_ptr<Middleware>> middlewares_;
  std::unique_ptr<Router> router_;
};
