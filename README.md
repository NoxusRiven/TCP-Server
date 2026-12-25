# Intro
Asynchronous TCP server written in C++ with asio, that allows user to provide custom request handler.

- Request Handler - Callback that has sygnature:
    1. Params:
        * Request - client's message
        * Response - server's message
    2. Return:
        bool wrapped in asio awaitable (async bool).

# Build
To build this project CMake is required to fetch asio, and to export library and/or create executable for tests/plain tcp server.
No client built in, to check if server works netcat can be used, or web

- Build commands in order:
    * cmake -B build
    * cmake --build build (optional flag: -DBUILD_TCP_TEST=OFF to not build exec just lib)
- If command above doesnt work try:
    * cmake --build build --target server_tcp_test
- Run:
    * ./build/server_tcp_test