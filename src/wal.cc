#include "wal.h"

#include <fcntl.h>
#include <unistd.h>

#include <string>

#include "coding.h"
#include "memtable.h"

size_t Replay(const std::string& log, MemTable& mt) {
  size_t pos{0};
  while (pos < log.size()) {
    DecodeResult res = Decode(log, pos);
    if (res.status != DecodeStatus::kSuccess) {
      return pos;
    }

    if (res.type == RecordType::kPut) {
      mt.Put(res.key, res.value.value());
    } else if (res.type == RecordType::kDelete) {
      mt.Delete(res.key);
    }

    pos = res.next_pos;
  }
  return pos;
}

bool WalWriter::Append(const std::string& record, bool sync) {
  if (stop_) return false;
  ssize_t sz = record.size();
  ssize_t pos = 0;
  while (pos < sz) {
    ssize_t write_res = write(fd_, record.data() + pos, sz - pos);
    if (write_res == -1) {
      stop_ = true;
      return false;
    }
    pos += write_res;
  }
  if (sync) {
    if (fsync(fd_) == -1) {
      stop_ = true;
      return false;
    }
  }
  return true;
}
