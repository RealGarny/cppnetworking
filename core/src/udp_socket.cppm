module;
#include <WinSock2.h>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
export module networking:udpSocket;

import :baseSocket;
import :endpoint;

export class UdpSocket : public BaseSocket {
public:
  UdpSocket() : BaseSocket(SOCK_DGRAM, IPPROTO_UDP) {}

  void sendTo(std::string_view data, const Endpoint &target) {
    sockaddr_in dest = makeSockAddr(target.ip, target.port);
    int sent = sendto(handle(), data.data(), static_cast<int>(data.size()), 0,
                      reinterpret_cast<sockaddr *>(&dest), sizeof(dest));

    if (sent == SOCKET_ERROR) {
      throwLastError("UDP sendto failed");
    }
  }

  std::pair<std::string, Endpoint> receiveFrom(std::size_t maxBytes = 1024) {
    std::vector<char> buffer(maxBytes);
    sockaddr_in senderAddr{};
    int senderSize = sizeof(senderAddr);

    int received =
        recvfrom(handle(), buffer.data(), static_cast<int>(buffer.size()), 0,
                 reinterpret_cast<sockaddr *>(&senderAddr), &senderSize);

    if (received == SOCKET_ERROR) {
      throwLastError("UDP recvfrom failed");
    }

    return {std::string(buffer.data(), received), parseSockAddr(senderAddr)};
  }
};