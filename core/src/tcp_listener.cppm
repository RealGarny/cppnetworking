module;
#include <WinSock2.h>
#include <stdexcept>
#include <string>
export module networking:tcpListener;

import :tcpSocket;

export class TcpListener {
public:
  TcpListener(uint16_t port)
      : sock_{socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)} {
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock_, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) ==
        SOCKET_ERROR) {
      closesocket(sock_);
      throw std::runtime_error("Bind failed: " +
                               std::to_string(WSAGetLastError()));
    };

    if (listen(sock_, SOMAXCONN) == SOCKET_ERROR) {
      int err = WSAGetLastError();
      closesocket(sock_);
      throw std::runtime_error("Listen failed: " + std::to_string(err));
    }
  }

  TcpSocket acceptClient() {
    sockaddr_in clientAddr{};
    int clientSize = sizeof(clientAddr);

    return TcpSocket{
        accept(sock_, reinterpret_cast<sockaddr *>(&clientAddr), &clientSize)};
  }

  ~TcpListener() {
    if (sock_ != INVALID_SOCKET) {
      closesocket(sock_);
    }
  }

  // no copy
  TcpListener(const TcpListener &) = delete;
  TcpListener &operator=(const TcpListener &) = delete;

private:
  SOCKET sock_;
};