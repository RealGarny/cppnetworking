module;
#include <string>
export module networking:endpoint;

export struct Endpoint {
  std::string ip;
  uint16_t port = 0;
};