#include "OrderService.h"

Response OrderService::handle(const Request &request) {
  // Mock logic
  if (request.getMethod() == HttpMethod::GET) {
    return Response::ok("{\"orders\": [{\"id\": 101, \"item\": \"Book\"}]}");
  }
  return Response::ok("{\"message\": \"Order placed\"}");
}
