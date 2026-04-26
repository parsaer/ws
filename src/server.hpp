#pragma once
#include <vector>
#include "client.hpp"

class Server {
public:
  Server(int port); 
  ~Server();

  int accept_client(); // returns new fd or -1
  void remove_client(int fd);
  Client& get_client(int fd); // throws if not found

  int fd() const { return server_fd_; }

  std::vector<Client>& clients() { return clients_; }
  const std::vector<Client>& clients() const { return clients_; }

private:
  int server_fd_;
  std::vector<Client> clients_;
};