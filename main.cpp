#include "backend/OrderService.h"
#include "backend/UserService.h"
#include "concurrency/ThreadPool.h"
#include "core/ApiGateway.h"
#include "core/Request.h"
#include "core/Response.h"
#include "middleware/AuthMiddleware.h"
#include "middleware/LoggingMiddleware.h"
#include "middleware/RateLimitMiddleware.h"
#include <atomic>
#include <iostream>
#include <memory>
#include <thread>
#include <vector>

void printResponse(const std::string &requestId, const Response &response) {
  static std::mutex coutMutex;
  std::lock_guard<std::mutex> lock(coutMutex);
  std::cout << "[Main] Request " << requestId << " -> "
            << response.getStatusCode() << " " << response.getBody()
            << std::endl;
}

int main() {
  std::cout << "Starting Mini API Gateway..." << std::endl;

  // Gateway setup
  ApiGateway gateway;

  // Add Middleware
  gateway.addMiddleware(std::make_shared<LoggingMiddleware>());
  gateway.addMiddleware(std::make_shared<AuthMiddleware>());
  gateway.addMiddleware(std::make_shared<RateLimitMiddleware>(
      2)); // Rate limit: 2 requests per minute

  // Setup Router and Backends
  auto router = std::make_unique<Router>();
  router->addRoute(HttpMethod::GET, "/users", std::make_shared<UserService>());
  router->addRoute(HttpMethod::POST, "/users", std::make_shared<UserService>());
  router->addRoute(HttpMethod::GET, "/orders",
                   std::make_shared<OrderService>());

  gateway.setRouter(std::move(router));

  // Setup ThreadPool
  ThreadPool pool(4);
  std::vector<std::future<void>> futures;

  // Simulate Requests
  struct TestRequest {
    std::string id;
    Request req;
  };

  std::vector<TestRequest> requests = {
      // Valid Request
      {"1", Request(HttpMethod::GET, "/users/1",
                    {{"Authorization", "Bearer valid_token"}}, "", "clientA")},

      // Unauthorized
      {"2", Request(HttpMethod::GET, "/users/1", {}, "", "clientB")},

      // Not Found
      {"3", Request(HttpMethod::GET, "/unknown",
                    {{"Authorization", "Bearer valid_token"}}, "", "clientA")},

      // Rate Limit Test (Client C) - 3 requests, limit is 2
      {"4", Request(HttpMethod::GET, "/orders",
                    {{"Authorization", "Bearer valid_token"}}, "", "clientC")},
      {"5", Request(HttpMethod::GET, "/orders",
                    {{"Authorization", "Bearer valid_token"}}, "", "clientC")},
      {"6", Request(HttpMethod::GET, "/orders",
                    {{"Authorization", "Bearer valid_token"}}, "", "clientC")},
  };

  for (const auto &testReq : requests) {
    // Capture by value for thread safety
    futures.emplace_back(pool.enqueue([&gateway, testReq]() {
      Response resp = gateway.processRequest(testReq.req);
      printResponse(testReq.id, resp);
    }));
  }

  // Wait for all requests
  for (auto &f : futures) {
    f.wait();
  }

  std::cout << "All requests processed." << std::endl;
  return 0;
}
