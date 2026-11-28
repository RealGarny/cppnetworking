module;
#include <WinSock2.h>
#include <utility>
export module networking:tcpListener;

import :tcpSocket;
import :baseSocket;

export class TcpListener : public BaseSocket {
public:
  explicit TcpListener(uint16_t port) : BaseSocket(SOCK_STREAM, IPPROTO_TCP) {
    BOOL opt = TRUE;
    if (setsockopt(handle(), SOL_SOCKET, SO_REUSEADDR,
                   reinterpret_cast<const char *>(&opt),
                   sizeof(opt)) == SOCKET_ERROR) {
      throwLastError("setsockopt(SO_REUSEADDR) failed");
    }

    bindPort(port);

    if (listen(handle(), SOMAXCONN) == SOCKET_ERROR) {
      throwLastError("Listen failed");
    }
  }

  std::pair<TcpSocket, Endpoint> acceptClient() {
    sockaddr_in clientAddr{};
    int clientSize = sizeof(clientAddr);

    return {
        TcpSocket{accept(handle(), reinterpret_cast<sockaddr *>(&clientAddr),
                         &clientSize)},
        parseSockAddr(clientAddr)};
  }
};