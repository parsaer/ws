#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

int main(void) 
{
  // create socket, then bind it, listen, hello
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) 
  {
    std::cerr << "Failed to create socket\n";
    return 1;
  }

  sockaddr_in address;
  memset(&address, 0, sizeof(address));
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(8080);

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

  std::cout << "Server listening on port 8080...\n";

  while (true) 
  {
    int client_fd = accept(server_fd, nullptr, nullptr);
    if(client_fd < 0) 
    {
      std::cerr << "Accept failed\n";
      close(server_fd);
      return 1;
    }

    std::cout << "Connected\n";

    const char* msg = "Welcome to the echo server\n";
    send(client_fd, msg, strlen(msg), 0);

    char buffer[1024];
    while(true) 
    {
      memset(buffer, 0, sizeof(buffer));
      int bytes_received = recv(client_fd, buffer, sizeof(buffer)-1, 0);

      if (bytes_received <= 0) 
      {
        std::cout << "Client disconnected\n"; break;
      }
      std::cout << "Received: " << buffer << '\n';
    }
    close(client_fd);
  }
  close(server_fd);

  return 0;
}