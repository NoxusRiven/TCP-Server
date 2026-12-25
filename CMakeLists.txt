cmake_minimum_required(VERSION 3.21)
project(server_tcp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# asio fetch
FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-30-2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(asio)

# create asio INTERFACE, check if exists
if(NOT TARGET asio)
    find_package(Threads REQUIRED)
    add_library(asio INTERFACE)
    target_include_directories(asio INTERFACE ${asio_SOURCE_DIR}/asio/include)
    target_compile_definitions(asio INTERFACE ASIO_STANDALONE)
    target_link_libraries(asio INTERFACE Threads::Threads)
endif()

# source files
add_library(server_tcp STATIC src/server_tcp.cpp)

# include files (stored in source)
target_include_directories(server_tcp PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(server_tcp PUBLIC asio)

# exec for tests, will be built only in this project
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    option(BUILD_TCP_TEST "Build test exec for server_tcp" ON)

    if (BUILD_TCP_TEST)
        add_executable(server_tcp_test test/main.cpp)
        target_link_libraries(server_tcp_test PRIVATE server_tcp)
    endif()
endif()