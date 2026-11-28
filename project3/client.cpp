#include <iostream>
#include <string>
#include <string_view>

import networking;

void handleRequest(TcpSocket &socket, std::string_view string) {
  std::cout << "sending request to the server...\n";
  socket.sendAll(string.data());

  std::string response = socket.receive();
  std::cout << response << "\n";
}

int main() {
  WinsockSession wsa;

  while (true) {
    std::string input;

    if (std::getline(std::cin, input)) {
      TcpSocket clientSocket = TcpSocket{};
      clientSocket.connectTo("127.0.0.1", 1280);
      handleRequest(clientSocket, input);
    }
  }

  return 0;
}