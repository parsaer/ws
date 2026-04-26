#pragma once
#include <string>

// Returns true if the message was a command (handled), false if it's chat.
// response: what to send back to the sender.
// broadcast_msg: what to broadcast to others (will be prefixed with sender name).
bool handle_command(const std::string& raw_msg,
                    std::string& response,
                    std::string& broadcast_msg);