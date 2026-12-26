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

bool CheckLength(const std::string& in, size_t pos, uint32_t len) {
  return in.size() - pos >= len;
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
  RecordType type;
  if (!CheckLength(record, pos, sizeof(type))) return out;
  type = ReadRecordType(record, pos);
  pos += sizeof(type);
  uint32_t sz;
  if (!CheckLength(record, pos, sizeof(sz))) return out;
  sz = ReadU32(record, pos);
  pos += sizeof(sz);
  std::string key;
  if (!CheckLength(record, pos, sz)) return out;
  key = ReadString(record, pos, sz);
  pos += sz;
  out.type = type;
  out.key = key;
  if (type == RecordType::kPut) {
    if (!CheckLength(record, pos, sizeof(sz))) return out;
    sz = ReadU32(record, pos);
    pos += sizeof(sz);
    std::string value;
    if (!CheckLength(record, pos, sz)) return out;
    value = ReadString(record, pos, sz);
    pos += sz;
    out.value = value;
  }
  out.next_pos = pos;
  out.status = DecodeStatus::kSuccess;
  return out;
}
