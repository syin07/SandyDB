#ifndef SANDYDB_WAL_H_
#define SANDYDB_WAL_H_

#include <fcntl.h>
#include <unistd.h>

#include <stdexcept>
#include <string>

#include "memtable.h"

size_t Replay(const std::string& log, MemTable& mt);

class WalWriter {
 public:
  explicit WalWriter(const std::string& path) {
    fd_ = open(path.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd_ == -1) {
      throw std::runtime_error("error when opening file: " + path);
    }
  }

  ~WalWriter() { close(fd_); }

  WalWriter(const WalWriter&) = delete;
  WalWriter& operator=(const WalWriter&) = delete;

  bool Append(const std::string& record, bool sync);

 private:
  int fd_;
  bool stop_{false};
};

#endif  // SANDYDB_WAL_H_
