#pragma once

#include "BackendService.h"

class UserService : public BackendService {
public:
  Response handle(const Request &request) override;
};
