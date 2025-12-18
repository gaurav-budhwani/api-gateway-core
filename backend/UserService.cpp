#include "UserService.h"

Response UserService::handle(const Request &request) {
  // Mock logic
  if (request.getMethod() == HttpMethod::GET) {
    return Response::ok("{\"users\": [{\"id\": 1, \"name\": \"Alice\"}]}");
  }
  return Response::ok("{\"message\": \"User created\"}");
}
