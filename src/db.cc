#include "db.h"

#include <unistd.h>

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "coding.h"
#include "memtable.h"
#include "wal.h"

DB::DB(const std::string& path) : walwriter_(path) {
  std::ifstream file(path, std::ios::binary);
  if (!file.is_open())
    throw std::runtime_error("failed to open log for reading: " + path);
  std::ostringstream buffer;
  buffer << file.rdbuf();

  std::string log = buffer.str();

  size_t pos = Replay(log, memtable_);
  if (truncate(path.c_str(), pos) == -1)
    throw std::runtime_error("failed to truncate log file");
}

bool DB::Put(const std::string& key, const std::string& value) {
  std::string record = EncodePut(key, value);
  if (!walwriter_.Append(record, false)) return false;
  memtable_.Put(key, value);
  return true;
}

std::optional<std::string> DB::Get(const std::string& key) const {
  GetResult res = memtable_.Get(key);
  if (res.status == GetStatus::kNotFound || res.status == GetStatus::kDeleted)
    return std::nullopt;
  return res.value;
}
bool DB::Delete(const std::string& key) {
  std::string record = EncodeDelete(key);
  if (!walwriter_.Append(record, false)) return false;
  memtable_.Delete(key);
  return true;
}
