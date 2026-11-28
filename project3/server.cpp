#include <array>
#include <format>
#include <iostream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

import networking;
import studentRepository;

struct CommandView {
  std::string_view name;
  std::string_view args;
};

CommandView parseCommand(std::string_view input) {
  while (!input.empty() && (input.back() == '\n' || input.back() == '\r')) {
    input.remove_suffix(1);
  }

  const auto pos = input.find(' ');

  if (pos == std::string_view::npos)
    return {input, {}};

  return {input.substr(0, pos), input.substr(pos + 1)};
}

template <typename T> T parseNumber(std::string_view input) {
  if (input.empty())
    throw std::invalid_argument{"Expected number"};

  T value{};

  const auto end = input.data() + input.size();

  const auto [ptr, ec] = std::from_chars(input.data(), end, value);

  if (ec != std::errc{} || ptr != end)
    throw std::invalid_argument{"Invalid number"};

  return value;
}

std::vector<std::string_view> split(std::string_view str, char delim) {
  std::vector<std::string_view> parts;
  size_t start = 0;
  while (true) {
    size_t pos = str.find(delim, start);
    if (pos == std::string_view::npos) {
      parts.push_back(str.substr(start));
      break;
    }
    parts.push_back(str.substr(start, pos - start));
    start = pos + 1;
  }
  return parts;
}

std::vector<int> parseGrades(std::string_view gradesSv) {
  std::vector<int> result;
  for (auto part : split(gradesSv, ',')) {
    if (!part.empty()) {
      result.push_back(std::stoi(std::string(part)));
    }
  }
  return result;
}

std::string handleList(std::string_view args, StudentRepository &repo) {
  if (!args.empty())
    throw std::invalid_argument{"Expected LIST"};

  return repo.getAll();
}

std::string handleFilter(std::string_view args, StudentRepository &repo) {
  return repo.filterByAverageGreater(parseNumber<double>(args));
}

std::string handleDelete(std::string_view args, StudentRepository &repo) {
  return repo.remove(parseNumber<int>(args)) ? "OK: Student deleted\n"
                                             : "ERROR: Student ID not found\n";
}

std::string handleAdd(std::string_view args, StudentRepository &repo) {
  const auto parts = split(args, ';');

  if (parts.size() != 4)
    throw std::invalid_argument{
        "Expected ADD <Name>;<Group>;<Stipend>;<Grades>"};

  const auto id =
      repo.add(std::string(parts[0]), std::string(parts[1]),
               parseNumber<double>(parts[2]), parseGrades(parts[3]));

  return std::format("OK: Added student with ID {}\n", id);
}

std::string handleEdit(std::string_view args, StudentRepository &repo) {
  const auto parts = split(args, ';');

  if (parts.size() != 5)
    throw std::invalid_argument{
        "Expected EDIT <ID>;<Name>;<Group>;<Stipend>;<Grades>"};

  const auto ok = repo.update(
      parseNumber<int>(parts[0]), std::string(parts[1]), std::string(parts[2]),
      parseNumber<double>(parts[3]), parseGrades(parts[4]));

  return ok ? "OK: Student updated\n" : "ERROR: Student ID not found\n";
}
using CommandHandler = std::string (*)(std::string_view, StudentRepository &);

struct CommandEntry {
  std::string_view name;
  CommandHandler handler;
};

// Command format:
// LIST
// FILTER <min_avg>
// ADD <Full Name>;<Group>;<Scholarship>;<g1,g2,...>
// EDIT <ID>;<Full Name>;<Group>;<Scholarship>;<g1,g2,...>
// DEL <ID>

constexpr std::array commands{
    CommandEntry{"LIST", handleList}, CommandEntry{"FILTER", handleFilter},
    CommandEntry{"ADD", handleAdd}, CommandEntry{"EDIT", handleEdit},
    CommandEntry{"DEL", handleDelete}};

std::string processCommand(std::string_view rawCmd, StudentRepository &repo) {
  const auto [name, args] = parseCommand(rawCmd);

  const auto it = std::ranges::find(commands, name, &CommandEntry::name);

  if (it == commands.end())
    return "ERROR: Unknown command\n";

  try {
    return it->handler(args, repo);
  } catch (const std::invalid_argument &e) {
    return std::format("ERROR: Invalid arguments ({})\n", e.what());
  }
}

// Thread handler
void handleClientSession(TcpSocket client, Endpoint ep,
                         StudentRepository &repo) {
  std::cout << "[+] Client connected: " << ep << '\n';
  try {
    while (true) {
      std::string request = client.receive(4096);
      if (request.empty())
        break;
      std::string response = processCommand(request, repo);
      client.sendAll(response);
    }
  } catch (const std::exception &ex) {
    std::cerr << "[!] Session error (" << ep << "): " << ex.what() << '\n';
  }
  std::cout << "[-] Client disconnected: " << ep << '\n';
}

int main() {
  try {
    WinsockSession wsa;
    StudentRepository repo;
    uint16_t port = 1280;
    TcpListener server(port);

    std::vector<std::jthread> clientThreads;

    std::cout << "Multithreaded Server is listening on port " << port
              << "...\n";

    while (true) {
      auto [clientSocket, endpoint] = server.acceptClient();

      std::erase_if(clientThreads,
                    [](const std::jthread &t) { return !t.joinable(); });

      clientThreads.emplace_back(handleClientSession, std::move(clientSocket),
                                 std::move(endpoint), std::ref(repo));
    }
  } catch (const std::exception &ex) {
    std::cerr << "Fatal server error: " << ex.what() << '\n';
    return 1;
  }
}