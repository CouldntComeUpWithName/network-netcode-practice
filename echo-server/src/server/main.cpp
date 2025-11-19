#include <asio.hpp>
#include <print>

using asio::ip::tcp;

struct session {
  static constexpr uint32_t LEN = 1024;
  
  tcp::socket socket;
  // TODO: replace that with std::string since we only receive and send text messages
  char data[LEN] {};
};

class sync_tcp_server {
  // TODO: 
};

//TODO
class async_tcp_server {
public:
private:
};

class co_async_tcp_server {
  // TODO:
};

void receive(std::shared_ptr<session> session);
void send(std::shared_ptr<session> session, size_t length);

void wait_for_connections(tcp::socket& socket, tcp::acceptor& acceptor)
{
  std::println("[Server]: waiting for connection...");
  acceptor.async_accept(socket, [&socket, &acceptor](std::error_code err) {
    if(!err)
    {
      std::println("[Server]: connection accepted");
      receive(std::make_shared<session>(std::move(socket)));
    }
    wait_for_connections(socket, acceptor); // well is it going to crash anyway?
  });
}

void receive(std::shared_ptr<session> session)
{
  session->socket.async_read_some(asio::buffer(session->data, session->LEN), 
    [session](std::error_code ec, size_t length) {
      
      if(!ec)
      {
        send(session, length);
        std::string_view msg(session->data, length);
        std::println("{}", msg);
      }
      else
      {
        if(ec == asio::error::eof)
        {
          return;
        }
        std::println("[Server]: error receiving data from client {}", ec.message());
      }
    }
  );
}

void send(std::shared_ptr<session> session, size_t length)
{
  asio::async_write(session->socket, asio::buffer(session->data, length),
    [session](std::error_code ec, size_t /* length */) {
      if(!ec)
      {
        receive(session);
      }
    }
  );
}

int main() 
{
  asio::io_context io_context;
  
  uint16_t port = 55555;
  
  tcp::acceptor acceptor(io_context, tcp::endpoint(tcp::v4(), port));
  tcp::socket sock(io_context);
  
  wait_for_connections(sock, acceptor);
  
  io_context.run();
}