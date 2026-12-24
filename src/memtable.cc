#include "memtable.h"

#include <optional>
#include <string>

GetResult MemTable::Get(const std::string& key) const {
  auto it = memtable_.find(key);
  if (it == memtable_.end()) {
    return GetResult{};
  } else {
    const std::optional<std::string>& value = it->second;
    if (value == std::nullopt) {
      return GetResult{GetStatus::kDeleted, ""};
    } else {
      return GetResult{GetStatus::kFound, value.value()};
    }
  }
}

void MemTable::Put(const std::string& key, const std::string& value) {
  memtable_[key] = value;
}

void MemTable::Delete(const std::string& key) { memtable_[key] = std::nullopt; }
