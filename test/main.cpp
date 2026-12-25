#include "../src/server_tcp.hpp"

asio::awaitable<bool> handle_request(std::string *request, std::string *response)
{
    //echo server, user input = server output
    *response = *request;

    co_return true;
}


int main()
{
    TCP_Server server(handle_request);
    server.start();
}