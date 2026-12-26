#include "coding.h"

#include <cstdint>
#include <cstring>
#include <string>

void AppendU32(std::string& out, uint32_t n) {
  out.append(reinterpret_cast<const char*>(&n), sizeof(n));
}

void AppendRecordType(std::string& out, RecordType type) {
  uint8_t tp = static_cast<uint8_t>(type);
  out.append(reinterpret_cast<const char*>(&tp), sizeof(tp));
}

uint32_t ReadU32(const std::string& in, size_t pos) {
  uint32_t out;
  std::memcpy(&out, in.data() + pos, 4);
  return out;
}

RecordType ReadRecordType(const std::string& in, size_t pos) {
  uint8_t id;
  std::memcpy(&id, in.data() + pos, 1);
  RecordType type = static_cast<RecordType>(id);
  return type;
}

std::string ReadString(const std::string& in, size_t pos, uint32_t len) {
  return in.substr(pos, len);
}

std::string EncodePut(const std::string& key, const std::string& value) {
  std::string out{};
  AppendRecordType(out, RecordType::kPut);
  uint32_t key_sz = key.size();
  uint32_t value_sz = value.size();
  AppendU32(out, key_sz);
  out.append(key);
  AppendU32(out, value_sz);
  out.append(value);
  return out;
}

std::string EncodeDelete(const std::string& key) {
  std::string out{};
  AppendRecordType(out, RecordType::kDelete);
  uint32_t sz = key.size();
  AppendU32(out, sz);
  out.append(key);
  return out;
}

DecodeResult Decode(const std::string& record, size_t pos) {
  DecodeResult out{};
  RecordType type = ReadRecordType(record, pos);
  pos += sizeof(type);
  uint32_t sz = ReadU32(record, pos);
  pos += sizeof(sz);
  std::string key = ReadString(record, pos, sz);
  pos += sz;
  out.type = type;
  out.key = key;
  out.next_pos = pos;
  if (type == RecordType::kPut) {
    sz = ReadU32(record, pos);
    pos += sizeof(sz);
    std::string value = ReadString(record, pos, sz);
    pos += sz;
    out.value = value;
    out.next_pos = pos;
  }
  return out;
}
