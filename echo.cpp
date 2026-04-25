#include <iostream>
#include <vector>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include<sys/select.h>

struct Client {
  int fd;
  std::string name;
};

const int PORT = 8080;

int main(void) 
{
  // create socket, then bind it, listen, hello
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) 
  {
    std::cerr << "Failed to create socket\n";
    return 1;
  }

  int opt = 1;
  setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  sockaddr_in address;
  memset(&address, 0, sizeof(address));
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  if(bind(server_fd, (sockaddr*)(&address), sizeof(address)) < 0) 
  {
    std::cerr << "Bind failed\n";
    close(server_fd);
    return 1;
  }

  if(listen(server_fd, 5) < 0) 
  {
    std::cerr << "Listen failed\n";
    return 1;
  }

  std::cout << "Server listening on port " << PORT << "\n";

  std::vector<Client> clients; // all fds

  while (true) 
  {

    fd_set read_fds;
    FD_ZERO(&read_fds);
    FD_SET(server_fd, &read_fds); // first fd is server_fd

    /* max_fd should be the highest 
    fd number so update server fd */
    int max_fd = server_fd; 
    for (const auto& client: clients) 
    {
      FD_SET(client.fd, &read_fds);
      if(client.fd > max_fd) max_fd = client.fd;
    }

    int activity = select(max_fd+1, &read_fds, nullptr, nullptr, nullptr);

    if(activity < 0) 
    {
      std::cerr << "Select error\n"; continue;
    }

    // check server socket for new fd
    if(FD_ISSET(server_fd, &read_fds)) 
    {
      int client_fd = accept(server_fd, nullptr, nullptr);
      if(client_fd < 0) 
      {
        std::cerr << "Accept failed\n";
      } else 
      {
        std::cout << "New client connected. fd=" << client_fd << '\n';

        Client new_client;
        new_client.fd = client_fd;
        new_client.name = "anon_" + std::to_string(client_fd);

        clients.push_back(new_client);

        std::string msg = "Welcome, " + new_client.name + "! you are in the chat.\n";
        send(client_fd, msg.c_str(), msg.size(), 0);

        std::string join_msg = new_client.name + " joined the chat.\n";
        for(const auto& other: clients) 
        {
          if(other.fd != client_fd) 
          {
            send(other.fd, join_msg.c_str(), join_msg.size(), 0);
          }
        }
      }
    }

    for(auto it = clients.begin(); it != clients.end(); ) 
    {
      int client_fd = it->fd;
      std::string client_name = it->name;

      if (FD_ISSET(client_fd, &read_fds)) 
      {
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(client_fd, buffer, sizeof(buffer)-1, 0);

        if (bytes <= 0) 
        {
          std::cout << "Client fd=" << client_fd << " disconnected\n";

          close(client_fd);
          std::string leave_msg = client_name + " disconnected.\n";
          for (const auto& other : clients) 
          {
            if (other.fd != client_fd)
            {
              send(other.fd, leave_msg.c_str(), leave_msg.size(), 0);
            }
          }
          it = clients.erase(it); 
          continue;
        } 
        else 
        {

          std::string raw_msg(buffer, bytes);

          // /quit
          if (raw_msg == "/quit\n" or raw_msg == "/quit\r\n")
          {
            std::string bye = "Disconnected!\n";
            send(client_fd, bye.c_str(), bye.size(), 0);
            close(client_fd);
            std::string quit_msg = client_name + " left.\n";
            for (const auto& other: clients) 
            {
              if(other.fd != client_fd)
              {
                send(other.fd, quit_msg.c_str(), quit_msg.size(), 0);
              }
            }
            it = clients.erase(it);
            continue;
          }

          if (raw_msg.rfind("/nick ", 0) == 0) 
          {
            std::string new_name = raw_msg.substr(6);

            // remove trailings
            while (!new_name.empty() and (new_name.back() == '\n' or new_name.back() == '\r')) new_name.pop_back();

            std::string old_name = it->name;
            it->name = new_name;

            std::string announce = old_name + " is now " + new_name + '\n';
            for(const auto& other: clients) 
            {
              send(other.fd, announce.c_str(), announce.size(), 0);
            }
            // ++it;
            continue;
          }

          // normal broadcast
          std::cout << "Received from " << client_name << ": " << raw_msg;

          std::string chat_msg = "[" + client_name + "] " + raw_msg;
          for (const auto& other : clients) 
          {
            if (other.fd != client_fd)
            {
              send(other.fd, chat_msg.c_str(), chat_msg.size(), 0);
            }
          }
        }
      }
      ++it;
    }
  }
  close(server_fd);

  return 0;
}