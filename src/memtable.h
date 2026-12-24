#ifndef SANDYDB_MEMTABLE_H_
#define SANDYDB_MEMTABLE_H_

#include <map>
#include <optional>
#include <string>

enum class GetStatus { kFound, kNotFound, kDeleted };

struct GetResult {
  GetStatus status{GetStatus::kNotFound};
  std::string value;
};

class MemTable {
 public:
  GetResult Get(const std::string& key) const;
  void Put(const std::string& key, const std::string& value);
  void Delete(const std::string& key);

 private:
  std::map<std::string, std::optional<std::string>> memtable_;
};

#endif  // SANDYDB_MEMTABLE_H_
