#include <WinSock2.h>
#include <algorithm>
#include <iostream>
#include <rpcndr.h>
#include <string>

import networking;

int main() {
  WinsockSession wsa;
  TcpListener server{1280};

  while (true) {
    TcpSocket clientSocket = server.acceptClient();

    std::string message = clientSocket.recieve();
    std::cout << "Recieved Message: " << message << "\n";
    std::reverse(message.begin(), message.end());
    clientSocket.sendAll(message);
  }

  return 0;
}