// line_connection.h — one line in, one line out.
// Staff-provided. Do not modify.
//
// RemoteMatch is written against this interface rather than against
// TcpLineClient, so a test can inject a connection with scripted lines and
// never open a socket.

#ifndef EC327_LINE_CONNECTION_H
#define EC327_LINE_CONNECTION_H

#include <string>

#include "game_types.h"

class LineConnection {
 public:
  virtual ~LineConnection() = default;

  // Blocks until a full line arrives. `out` has no trailing newline.
  // NetworkError if the connection dropped.
  virtual Status readLine(std::string& out) = 0;

  // Sends one line; the newline is appended.
  virtual Status writeLine(const std::string& line) = 0;
};

// Blocking TCP client. Implemented in tcp_line_client.cpp.
class TcpLineClient : public LineConnection {
 public:
  TcpLineClient();
  ~TcpLineClient() override;

  // NetworkError if the host is unreachable.
  Status connect(const std::string& host, int port);

  Status readLine(std::string& out) override;
  Status writeLine(const std::string& line) override;

 private:
  int fd_;
  std::string buffer_;
};

#endif  // EC327_LINE_CONNECTION_H
