#pragma once

#include "Request.h"
#include "RequestContext.h"
#include "Response.h"
#include <functional>

class Middleware {
public:
  virtual Response handle(const Request &request, RequestContext &context,
                          std::function<Response()> next) = 0;

  virtual ~Middleware() = default;
};
