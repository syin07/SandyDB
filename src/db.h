#ifndef SANDYDB_DB_H_
#define SANDYDB_DB_H_

#include <optional>
#include <string>

#include "memtable.h"
#include "wal.h"

class DB {
 public:
  explicit DB(const std::string& path);

  bool Put(const std::string& key, const std::string& value);
  std::optional<std::string> Get(const std::string& key) const;
  bool Delete(const std::string& key);

 private:
  MemTable memtable_;
  WalWriter walwriter_;
};

#endif  // SANDYDB_DB_H_
