#pragma once

#include "../core/Request.h"
#include "../core/Response.h"

class BackendService {
public:
  virtual Response handle(const Request &request) = 0;
  virtual ~BackendService() = default;
};
