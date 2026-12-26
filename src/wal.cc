#include "wal.h"

#include <string>

#include "coding.h"
#include "memtable.h"

void Replay(const std::string& log, MemTable& mt) {
  size_t pos{0};
  while (pos < log.size()) {
    DecodeResult res = Decode(log, pos);
    if (res.status != DecodeStatus::kSuccess) {
      return;
    }

    if (res.type == RecordType::kPut) {
      mt.Put(res.key, res.value.value());
    } else if (res.type == RecordType::kDelete) {
      mt.Delete(res.key);
    }

    pos = res.next_pos;
  }
}
