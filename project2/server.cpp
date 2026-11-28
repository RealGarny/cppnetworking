#include <iostream>

import networking;

std::string_view processMessage(std::string_view text) noexcept {
  if (text.size() % 2 == 0) {
    if (text.size() >= 6) {
      text.remove_prefix(3); // remove first 3 symbols
      text.remove_suffix(2); // remove 2 last symbols
    } else {
      return {};
    }
  }
  return text;
}

int main() {
  try {
    WinsockSession wsa;
    UdpSocket server;
    uint16_t port = 1280;
    server.bindPort(port);

    std::cout << "UDP Server is listening on port " << port << "...\n";

    while (true) {
      auto [request, sender] = server.receiveFrom();

      std::cout << "[" << sender.ip << ":" << sender.port << "] "
                << "Received (" << request.size() << " chars): " << request
                << '\n';

      std::string_view result = processMessage(request);

      server.sendTo(result, sender);
    }
  } catch (const std::exception &ex) {
    std::cerr << "UDP Server error: " << ex.what() << '\n';
    return 1;
  }
}