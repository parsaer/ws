#include "server.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>
#include <cstring>
#include <algorithm>

Server::Server(int port) 
{
  server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd_ < 0) 
  {
    std::cerr << "Socket creation failed\n";
    exit(1);
  }

  int opt = 1;
  setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(port);

  if (bind(server_fd_, (sockaddr*)&address, sizeof(address)) < 0) 
  {
    std::cerr << "Bind failed\n";
    exit(1);
  }

  if (listen(server_fd_, 5) < 0) 
  {
    std::cerr << "Listen failed\n";
    exit(1);
  }

  std::cout << "Server listening on port " << port << "\n";
}

Server::~Server() 
{
  for (auto& c : clients_) close(c.fd);
  close(server_fd_);
}

int Server::accept_client() 
{
  int fd = accept(server_fd_, nullptr, nullptr);
  if (fd >= 0) clients_.push_back({fd, "anon_" + std::to_string(fd)});
  return fd;
}

void Server::remove_client(int fd) 
{
  close(fd);
  clients_.erase(
      std::remove_if(clients_.begin(), clients_.end(),
                    [fd](const Client& c) { return c.fd == fd; }),
      clients_.end()
  );
}

Client& Server::get_client(int fd) {
  for (auto& c : clients_) {
    if (c.fd == fd) return c;
  }
  throw std::runtime_error("Client not found");
}
