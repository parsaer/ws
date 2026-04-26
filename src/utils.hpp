#pragma once
#include "server.hpp"
#include <sys/socket.h>

inline void broadcast(Server& server, const std::string& msg, int exclude_fd) 
{
  for (const auto& c : server.clients())
    if (c.fd != exclude_fd)
      send(c.fd, msg.c_str(), msg.size(), 0);
}
