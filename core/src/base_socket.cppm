module;
#include <WinSock2.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <ws2tcpip.h>
export module networking:baseSocket;

import :endpoint;

export class BaseSocket {

  //-- constructors
public:
  ~BaseSocket() { close(); }

  BaseSocket(const BaseSocket &) = delete;
  BaseSocket &operator=(const BaseSocket &) = delete;

  BaseSocket(BaseSocket &&other) noexcept
      : sock_(std::exchange(other.sock_, INVALID_SOCKET)) {}

protected:
  explicit BaseSocket(SOCKET s) : sock_(s) {
    if (sock_ == INVALID_SOCKET) {
      throwLastError("Socket creation failed");
    }
  }

  BaseSocket(int type, int protocol)
      : BaseSocket(socket(AF_INET, type, protocol)) {}

  //-- methods
public:
  void bindPort(uint16_t port) {
    sockaddr_in addr = makeSockAddr("0.0.0.0", port);
    if (bind(sock_, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) ==
        SOCKET_ERROR) {
      throwLastError("Bind failed");
    }
  }

  //-- helpers
protected:
  static sockaddr_in makeSockAddr(std::string_view ip, uint16_t port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    std::string ipStr(ip);
    if (inet_pton(AF_INET, ipStr.c_str(), &addr.sin_addr) <= 0) {
      throw std::runtime_error("Invalid IP address: " + ipStr);
    }
    return addr;
  }

  static Endpoint parseSockAddr(const sockaddr_in &addr) {
    char ipBuf[INET_ADDRSTRLEN]{};
    inet_ntop(AF_INET, &addr.sin_addr, ipBuf, sizeof(ipBuf));
    return {std::string(ipBuf), ntohs(addr.sin_port)};
  }

  [[noreturn]] static void throwLastError(std::string_view prefix) {
    throw std::runtime_error(std::string(prefix) + ": " +
                             std::to_string(WSAGetLastError()));
  }

  SOCKET handle() const noexcept { return sock_; }

private:
  void close() {
    if (sock_ == INVALID_SOCKET)
      return;
    closesocket(sock_);
    sock_ = INVALID_SOCKET;
  }

  SOCKET sock_;
};