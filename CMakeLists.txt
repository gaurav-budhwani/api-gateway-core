cmake_minimum_required(VERSION 3.10)
project(api_gateway LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(api_gateway
    main.cpp
    core/ApiGateway.cpp
    routing/Router.cpp
    concurrency/ThreadPool.cpp
    backend/UserService.cpp
    backend/OrderService.cpp
)

target_include_directories(api_gateway PRIVATE
    core
    middleware
    routing
    backend
    concurrency
)

find_package(Threads REQUIRED)
target_link_libraries(api_gateway PRIVATE Threads::Threads)
