module;
#include <WinSock2.h>
#include <stdexcept>
export module networking:winsockSession;

export class WinsockSession {
public:
  WinsockSession() {
    WSADATA wsaData{};
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
      throw std::runtime_error("initialization error");
    }
  }

  ~WinsockSession() { WSACleanup(); }

  WinsockSession(const WinsockSession &) = delete;
  WinsockSession &operator=(const WinsockSession &) = delete;
};