#pragma once

#include "BackendService.h"

class OrderService : public BackendService {
public:
  Response handle(const Request &request) override;
};
