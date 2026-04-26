#include "server.hpp"
#include "handler.hpp"
#include "utils.hpp"
#include <sys/select.h>
#include <iostream>
#include <cstring>
#include <unistd.h>

const int PORT = 8080;

int main(void) 
{
  Server server(PORT);

  while (true) 
  {
    fd_set read_fds;
    FD_ZERO(&read_fds);
    FD_SET(server.fd(), &read_fds);

    int max_fd = server.fd(); 
    for (const auto& c: server.clients()) 
    {
      FD_SET(c.fd, &read_fds);
      if(c.fd > max_fd) max_fd = c.fd;
    }

    // wait for activity
    int activity = select(max_fd+1, &read_fds, nullptr, nullptr, nullptr);

    if(activity < 0) 
    {
      std::cerr << "Select error\n"; continue;
    }

    // check server socket for new fd
    if(FD_ISSET(server.fd(), &read_fds)) 
    {
      int fd = server.accept_client();
      if (fd >= 0) 
      {
        Client& client = server.get_client(fd);
        std::string welcome = "Welcome, " + client.name + "! You are in the chat.\n";
        send(fd, welcome.c_str(), welcome.size(), 0);
        broadcast(server, client.name + " joined the chat.\n", fd);
      }
    }

    // process client msg
    for(auto it = server.clients().begin(); it != server.clients().end(); ) 
    {
      int fd = it->fd;
      if (!FD_ISSET(fd, &read_fds)) 
      {
        ++it;
        continue;
      }
      char buffer[1024] = {};
      int bytes = recv(fd, buffer, sizeof(buffer)-1, 0);

      if (bytes <= 0) 
      {
        std::string name = it->name;
        broadcast(server, name + " disconnected.\n", fd);
        close(fd);
        it = server.clients().erase(it);
        continue;
      }

      std::string raw(buffer, bytes);
      std::string response, broadcast_msg;

      if (handle_command(raw, response, broadcast_msg)) 
      {
        if (raw.rfind("/nick ", 0) == 0) 
        {
          std::string new_name = broadcast_msg.substr(7);
          if (!new_name.empty() && (new_name.back() == '\n' || new_name.back() == '\r'))
            new_name.pop_back();
          it->name = new_name;
        }

        send(fd, response.c_str(), response.size(), 0);
        if (!broadcast_msg.empty()) 
        {
          broadcast(server, it->name + " " + broadcast_msg, fd);
        }

        if (raw == "/quit\n" || raw == "/quit\r\n") {
          close(fd);
          it = server.clients().erase(it);
          continue;
        }
      } 
      else 
      {
        std::string chat = "[" + it->name + "] " + raw;
        broadcast(server, chat, fd);
      }
      ++it;
    }
  }
  close(server.fd());

  return 0;
}