module;
#include <ostream>
#include <string>

export module networking:endpoint;

export struct Endpoint {
  std::string ip;
  uint16_t port = 0;

  friend std::ostream &operator<<(std::ostream &os, const Endpoint &ep) {
    return os << ep.ip << ':' << ep.port;
  }
};