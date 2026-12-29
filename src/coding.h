#ifndef SANDYDB_CODING_H_
#define SANDYDB_CODING_H_

#include <cstdint>
#include <optional>
#include <string>

enum class RecordType : uint8_t { kPut = 1, kDelete = 2 };

enum class DecodeStatus { kSuccess, kIncomplete, kCorrupt };

struct DecodeResult {
  DecodeStatus status{DecodeStatus::kIncomplete};
  RecordType type{RecordType::kPut};
  std::string key;
  std::optional<std::string> value;
  size_t next_pos{0};
};

std::string EncodePut(const std::string& key, const std::string& value);

std::string EncodeDelete(const std::string& key);

DecodeResult Decode(const std::string& record, size_t pos);

uint32_t Crc32c(const std::string& data);

#endif  // SANDYDB_CODING_H_
