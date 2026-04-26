#include "handler.hpp"

bool handle_command(const std::string& raw_msg,
                    std::string& response,
                    std::string& broadcast_msg)
{
  // `/quit`
  if (raw_msg == "/quit\n" || raw_msg == "/quit\r\n") {
    response = "Goodbye!\n";
    broadcast_msg = "left the chat.\n";
    return true;
  }

  // `/nick <newname>`
  if (raw_msg.rfind("/nick ", 0) == 0) 
  {
    std::string new_name = raw_msg.substr(6);
    // strip
    while (!new_name.empty() && (new_name.back() == '\n' || new_name.back() == '\r'))
      new_name.pop_back();
    broadcast_msg = "is now " + new_name + "\n";
    response = "Nickname changed to " + new_name + "\n";
    return true;
  }

  // normal chat
  return false;
}
