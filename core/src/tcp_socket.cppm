module;
#include <WinSock2.h>
#include <string>
#include <string_view>
#include <vector>
export module networking:tcpSocket;

import :baseSocket;

export class TcpSocket : public BaseSocket {
public:
  TcpSocket() : BaseSocket(SOCK_STREAM, IPPROTO_TCP) {}
  explicit TcpSocket(SOCKET existingSocket) : BaseSocket(existingSocket) {}

  void sendAll(std::string_view data) {
    int totalSent = 0;
    const int length = static_cast<int>(data.size());

    while (totalSent < length) {
      int sent = send(handle(), data.data() + totalSent, length - totalSent, 0);

      if (sent == SOCKET_ERROR)
        throwLastError("Send failed");

      totalSent += sent;
    }
  }

  void connectTo(std::string_view ip, uint16_t port) {
    sockaddr_in peer = makeSockAddr(ip, port);

    if (connect(handle(), reinterpret_cast<sockaddr *>(&peer), sizeof(peer)) ==
        SOCKET_ERROR)
      throwLastError("Connect failed");
  }

  [[nodiscard]] std::string receive(std::size_t maxBytes = 1024) {
    std::vector<char> buffer(maxBytes);

    int received =
        recv(handle(), buffer.data(), static_cast<int>(buffer.size()), 0);

    if (received == SOCKET_ERROR)
      throwLastError("Receive failed");

    return std::string(buffer.data(), received);
  }
};