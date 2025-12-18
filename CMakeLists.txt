cmake_minimum_required(VERSION 3.10)
project(ApiGateway)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "-pthread")

include_directories(core middleware routing backend concurrency)

add_executable(api_gateway 
    main.cpp 
    core/ApiGateway.cpp 
    routing/Router.cpp 
    concurrency/ThreadPool.cpp
    backend/UserService.cpp
    backend/OrderService.cpp
)
