# API Gateway Core (Mini-Kong)

A production-style **Low Level Design (LLD)** implementation of an **API Gateway Core** in **C++17**, inspired by systems like Kong and Zuul.  
The project focuses on **clean object-oriented design, concurrency, extensibility, and correctness**, rather than networking frameworks.

This repository is intended to demonstrate **backend system design skills** suitable for **SDE / Backend Engineer interviews**.

---

## Overview

This project demonstrates:

- **Middleware Chain of Responsibility** for pluggable request processing
- **Concurrent request handling** using a thread pool
- **Immutable request model** for thread safety and predictability
- **Prefix-based routing** to backend services
- **Backend abstraction** via clean interfaces
- **Production-style build system** using CMake

All requests are simulated in-memory to keep the focus on **design and execution flow**, not networking.

---

## Architecture

### High-Level Flow

```
Client Request
      ↓
API Gateway
      ↓
Logging Middleware
      ↓
Authentication Middleware
      ↓
Rate Limiting Middleware
      ↓
Router
      ↓
Backend Service
      ↓
Response
```

---

## Design Decisions

### Middleware Pattern

The gateway uses the **Chain of Responsibility** pattern for request processing.

Each middleware:
- Receives the request and a request-scoped context
- Either forwards the request to the next middleware
- Or short-circuits the chain by returning a response

This allows new cross-cutting concerns (e.g., caching, metrics, circuit breaking)
to be added **without modifying the core gateway logic**.

---

### Middleware Order

The default middleware order is:

1. **Logging**
2. **Authentication**
3. **Rate Limiting**

This ensures:
- All requests are logged, including failures
- Unauthorized requests are rejected early
- Rate limits are enforced only for authenticated clients

---

### Concurrency Model

- Requests are executed asynchronously using a **fixed-size thread pool**
- Each request has its own **RequestContext**
- Shared state (e.g., rate limiter counters) is protected using mutexes
- No global mutable state is exposed to request handlers

---

## Components

### Core
- **ApiGateway**  
  Entry point that orchestrates middleware execution and routing.
- **Request**  
  Immutable representation of an HTTP-like request.
- **Response**  
  Response model with helper factory methods (401, 404, 429, 500).
- **RequestContext**  
  Request-scoped metadata container (authentication info, timing, debug data).
- **Middleware**  
  Abstract interface for request interception.

---

### Middleware
- **AuthMiddleware**  
  Validates `Authorization` headers (mocked logic).
- **RateLimitMiddleware**  
  Thread-safe sliding window rate limiter using shared counters protected by mutexes.
- **LoggingMiddleware**  
  Logs request lifecycle and execution time.

Middleware implementations are **header-only**, as they are lightweight and stateless.

---

### Routing & Backend
- **Router**  
  Prefix-based routing from `(Method, Path)` to backend services.
- **BackendService**  
  Interface for backend logic.
- **UserService / OrderService**  
  Mock backend implementations.

---

### Concurrency
- **ThreadPool**  
  Fixed-size thread pool for executing requests concurrently.

---

## Request Flow

1. Client submits a `Request` to the `ApiGateway`
2. Gateway creates a `RequestContext`
3. Request flows through the middleware chain
4. Router matches the request path to a backend service
5. Backend service handles the request
6. Response flows back through the chain to the caller

Failures (401, 429, 404) are handled via **middleware short-circuiting**.

---

## Build and Execution

### Requirements
- C++17 compatible compiler (`g++` or `clang++`)
- CMake ≥ 3.10
- POSIX threads (`pthread`)

---

### Build (CMake)

```bash
mkdir -p build
cd build
cmake ..
make
```

---

### Run

```bash
./api_gateway
```

---

## Sample Output

```
Starting Mini API Gateway...
[LOG] Incoming request: /users/1
[LOG] Request completed in 60us with status 200
[Main] Request 1 -> 200 {"users": [{"id": 1, "name": "Alice"}]}

[LOG] Incoming request: /users/1
[LOG] Request completed in 20us with status 401
[Main] Request 2 -> 401 Unauthorized

[LOG] Incoming request: /orders
[LOG] Request completed in 59us with status 429
[Main] Request 5 -> 429 Too Many Requests
```
---
