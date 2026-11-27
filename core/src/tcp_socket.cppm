module;
#include <WinSock2.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <ws2tcpip.h>
export module networking:tcpSocket;

export class TcpSocket {
public:
  TcpSocket() : sock_{socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)} {
    if (sock_ == INVALID_SOCKET) {
      throw std::runtime_error("Socket creation failed: " +
                               std::to_string(WSAGetLastError()));
    }
  }

  explicit TcpSocket(SOCKET existingSocket) : sock_{existingSocket} {
    if (sock_ == INVALID_SOCKET) {
      throw std::runtime_error("Invalid socket handle");
    }
  }

  ~TcpSocket() { close(); }

  TcpSocket(const TcpSocket &) = delete;
  TcpSocket &operator=(const TcpSocket &) = delete;

  void sendAll(std::string_view data) {
    int totalSent = 0;
    const int length = static_cast<int>(data.size());

    while (totalSent < length) {
      int sent = send(sock_, data.data() + totalSent, length - totalSent, 0);
      if (sent == SOCKET_ERROR) {
        throw std::runtime_error("Send failed: " +
                                 std::to_string(WSAGetLastError()));
      }
      totalSent += sent;
    }
  }

  void connectTo(std::string_view ip, uint16_t port) {
    sockaddr_in peer;
    peer.sin_family = AF_INET;
    peer.sin_port = htons(port);

    if (inet_pton(AF_INET, ip.data(), &peer.sin_addr) <= 0) {
      throw std::runtime_error("Invalid IP address");
    }

    if (connect(sock_, reinterpret_cast<sockaddr *>(&peer), sizeof(peer)) ==
        SOCKET_ERROR) {
      throw std::runtime_error("Connect failed: " +
                               std::to_string(WSAGetLastError()));
    }
  };

  [[nodiscard]] std::string recieve(std::size_t maxBytes = 1024) {
    std::vector<char> buffer(maxBytes);

    int received =
        recv(sock_, buffer.data(), static_cast<int>(buffer.size()), 0);

    if (received == SOCKET_ERROR) {
      throw std::runtime_error("Receive failed: " +
                               std::to_string(WSAGetLastError()));
    }
    return std::string(buffer.data(), received);
  };

private:
  void close() noexcept {
    if (sock_ == INVALID_SOCKET)
      return;
    closesocket(sock_);
    sock_ = INVALID_SOCKET;
  }

  SOCKET sock_ = INVALID_SOCKET;
};