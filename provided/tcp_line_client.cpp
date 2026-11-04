#include "line_connection.h"

#include <netdb.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

TcpLineClient::TcpLineClient() : fd_(-1) {}

TcpLineClient::~TcpLineClient() {
  if (fd_ >= 0) ::close(fd_);
}

Status TcpLineClient::connect(const std::string& host, int port) {
  struct addrinfo hints;
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;

  struct addrinfo* result = nullptr;
  std::string portStr = std::to_string(port);
  if (getaddrinfo(host.c_str(), portStr.c_str(), &hints, &result) != 0) {
    return Status::NetworkError;
  }

  Status status = Status::NetworkError;
  for (struct addrinfo* ai = result; ai != nullptr; ai = ai->ai_next) {
    int fd = ::socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
    if (fd < 0) continue;
    if (::connect(fd, ai->ai_addr, ai->ai_addrlen) == 0) {
      fd_ = fd;
      status = Status::Ok;
      break;
    }
    ::close(fd);
  }
  freeaddrinfo(result);
  return status;
}

Status TcpLineClient::readLine(std::string& out) {
  if (fd_ < 0) return Status::NetworkError;
  while (true) {
    size_t newline = buffer_.find('\n');
    if (newline != std::string::npos) {
      out = buffer_.substr(0, newline);
      if (!out.empty() && out.back() == '\r') out.pop_back();
      buffer_.erase(0, newline + 1);
      return Status::Ok;
    }
    char chunk[512];
    ssize_t n = ::recv(fd_, chunk, sizeof(chunk), 0);
    if (n <= 0) return Status::NetworkError;
    buffer_.append(chunk, static_cast<size_t>(n));
  }
}

Status TcpLineClient::writeLine(const std::string& line) {
  if (fd_ < 0) return Status::NetworkError;
  std::string data = line + "\n";
  size_t sent = 0;
  while (sent < data.size()) {
    ssize_t n = ::send(fd_, data.data() + sent, data.size() - sent, 0);
    if (n <= 0) return Status::NetworkError;
    sent += static_cast<size_t>(n);
  }
  return Status::Ok;
}

