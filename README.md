# API Gateway Core (Mini - Kong)

## Overview
A production-grade Low Level Design (LLD) of an API Gateway Core implemented in C++17.
This project demonstrates:
- **Middleware Chain of Responsibility**: Pluggable request processing.
- **Concurrent Request Handling**: Thread-safe execution using a ThreadPool.
- **Immutable Request Model**: Ensuring thread safety and predictability.
- **Routing**: Prefix-based routing to backend services.
- **Backend Abstraction**: Interfaces for extensible service integration.

## Architecture

## Design Decisions

### Middleware Pattern
The gateway uses a Chain of Responsibility pattern for request processing.
This allows new cross-cutting concerns (e.g., caching, metrics, circuit breaking)
to be added without modifying the core gateway logic.

### Middleware Order
The default order is:
1. Logging
2. Authentication
3. Rate Limiting

This ensures:
- All requests are logged, including failures.
- Unauthorized requests are rejected early.
- Rate limits are enforced only for authenticated clients.

### Concurrency Model
Requests are executed asynchronously using a fixed-size thread pool.
All shared state (e.g., rate limiting counters) is protected using mutexes,
while request-specific state is stored in request-scoped objects.

### Components
1. **Core**
   - `ApiGateway`: The main entry point. Orchestrates the middleware chain and routing.
   - `Request`: Immutable data holder for HTTP requests.
   - `Response`: Data holder for HTTP responses with factory methods.
   - `RequestContext`: Request-scoped container for per-request metadata (authentication info, timing, debug state). Not shared across requests.
   - `Middleware`: Abstract base class for intercepting requests.

2. **Middleware**
   - `AuthMiddleware`: Validates `Authorization` headers.
   - `RateLimitMiddleware`: Thread-safe sliding window rate limiter using shared counters protected by mutexes.
   - `LoggingMiddleware`: Logs request start/end and duration.

3. **Routing & Backend**
   - `Router`: Maps `(Method, Path)` to `BackendService`.
   - `BackendService`: Interface for backend logic.
   - `UserService` / `OrderService`: Mock implementations.

4. **Concurrency**
   - `ThreadPool`: Fixed-size thread pool for handling requests asynchronously.

## Flow
1. Client submits `Request` -> `ApiGateway`.
2. Gateway creates `RequestContext`.
3. Request passes through `Middleware` chain (Logging -> Auth -> RateLimit).
4. If passed, `Router` matches path to `BackendService`.
5. Service handles request and returns `Response`.
6. Response flows back up the chain.

## Build and execution
### Requirements
- C++17 compatible compiler (e.g., `g++` 7+)
- POSIX threads (`pthread`)

### Compile
```bash
g++ -std=c++17 -pthread main.cpp core/ApiGateway.cpp concurrency/ThreadPool.cpp routing/Router.cpp -o api_gateway
```

### Run
```bash
./api_gateway
```

## Sample Output
```
Starting Mini API Gateway...
[LOG] Incoming request: /users/1
[LOG] Incoming request: /users/1
[LOG] Request completed in 20us with status 401
[Main] Request 2 -> 401 Unauthorized
[LOG] Request completed in 60us with status 200
[Main] Request 1 -> 200 {"users": [{"id": 1, "name": "Alice"}]}
...
```
