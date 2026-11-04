#include "util.h"

std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> tokens;
  std::string current;
  for (char c : line) {
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(c);
    }
  }
  if (!current.empty()) tokens.push_back(current);
  return tokens;
}

std::string join(const std::vector<std::string>& tokens) {
  std::string line;
  for (const std::string& t : tokens) {
    if (!line.empty()) line.push_back(' ');
    line += t;
  }
  return line;
}

const char* statusName(Status s) {
  switch (s) {
    case Status::Ok: return "OK";
    case Status::InvalidArgument: return "INVALID_ARGUMENT";
    case Status::NotFound: return "NOT_FOUND";
    case Status::IoError: return "IO_ERROR";
    case Status::NetworkError: return "NETWORK_ERROR";
    case Status::ProtocolError: return "PROTOCOL_ERROR";
  }
  return "UNKNOWN";
}

