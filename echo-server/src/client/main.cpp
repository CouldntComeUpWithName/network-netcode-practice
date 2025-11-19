#include <asio.hpp>

#include <print>
#include <iostream>

using asio::ip::tcp;

std::error_code ec;

int main()
{
  asio::io_context io;
  
  std::string_view port = "55555";
  std::string_view localhost = "127.0.0.1";

  tcp::resolver resolver(io);

  tcp::resolver::results_type endpoints = resolver.resolve(tcp::v4(), localhost, port);

  tcp::socket socket(io);
  
  
  while(true) 
  {
    std::string message;
    std::getline(std::cin, message);
    
    asio::connect(socket, endpoints, ec);
    
    if(ec)
    {
      std::println("Error: {}", ec.message());
    }
    
    asio::write(socket, asio::buffer(message.c_str(), message.size()));
    socket.shutdown(asio::ip::tcp::socket::shutdown_send);

    char msg[1024];
    std::error_code ec;
    size_t sz = asio::read(socket, asio::buffer(msg), ec);

    if(!ec || ec == asio::error::eof) 
    {
      msg[sz] = '\0';
      std::println("Received: {}", msg);
    }
    else 
    {
      std::println("Error reading response from server: {}", ec.message());
    }
  }
  // socket.connect(endpoints);
}