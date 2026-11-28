#include <iostream>
#include <string>
#include <string_view>

import networking;

void handleRequest(UdpSocket &socket, std::string_view string,
                   const Endpoint &endpoint) {
  std::cout << "sending request to the server...\n";
  socket.sendTo(string, endpoint);

  auto [reply, from] = socket.receiveFrom();
  std::cout << reply << '\n';
}

int main() {
  WinsockSession wsa;
  UdpSocket clientSocket;
  const Endpoint serverAddr{"127.0.0.1", 1280};

  std::string input;

  while (std::getline(std::cin, input)) {
    handleRequest(clientSocket, input, serverAddr);
  }

  return 0;
}