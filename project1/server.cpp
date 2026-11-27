#include <WinSock2.h>
#include <functional>
#include <iostream>
#include <rpcndr.h>
#include <sstream>
#include <string>
#include <unordered_map>

import networking;

int main() {
  WinsockSession wsa;
  TcpListener server{1280};

  std::unordered_map<char, std::function<double(double, double)>> ops = {
      {'+', std::plus<double>()},
      {'-', std::minus<double>()},
      {'*', std::multiplies<double>()},
      {'/', std::divides<double>()}};

  while (true) {
    TcpSocket clientSocket = server.acceptClient();

    std::string message = clientSocket.recieve();
    std::cout << "Recieved Message: " << message << "\n";
    std::stringstream ss(message);

    double a, b;
    char comma1, comma2, op;

    if (ss >> a >> comma1 >> b >> comma2 >> op && comma1 == ',' &&
        comma2 == ',') {
      std::cout << "a = " << a << "\n";   // 12.2
      std::cout << "b = " << b << "\n";   // 20
      std::cout << "op = " << op << "\n"; // *
      clientSocket.sendAll(std::to_string(ops[op](a, b)));
    } else {
      std::string error = "Incorrect string format\n";
      std::cerr << error;
      clientSocket.sendAll(error);
    }
  }

  return 0;
}