#include "ApiGateway.h"

void ApiGateway::addMiddleware(std::shared_ptr<Middleware> middleware) {
  middlewares_.push_back(middleware);
}

void ApiGateway::setRouter(std::unique_ptr<Router> router) {
  router_ = std::move(router);
}

Response ApiGateway::processRequest(const Request &request) {
  RequestContext context; // Per-request context

  // Chain execution helper
  // We need to bind the index to the lambda to keep track of progress
  std::function<Response(size_t)> executeChain = [&](size_t index) -> Response {
    if (index >= middlewares_.size()) {
      // End of middleware chain, call router
      if (router_) {
        auto backendService = router_->route(request);
        if (backendService) {
          return backendService->handle(request);
        }
      }
      return Response::notFound();
    }

    // Call current middleware
    // The 'next' function passed to middleware just calls executeChain(index +
    // 1)
    return middlewares_[index]->handle(
        request, context, [&]() { return executeChain(index + 1); });
  };

  // Start chain
  try {
    return executeChain(0);
  } catch (const std::exception &e) {
    std::cerr << "Internal Error: " << e.what() << std::endl;
    return Response::internalError();
  } catch (...) {
    return Response::internalError();
  }
}
