#include "coding.h"

#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

void AppendU32(std::string& out, uint32_t n) {
  out.append(reinterpret_cast<const char*>(&n), sizeof(n));
}

void AppendRecordType(std::string& out, RecordType type) {
  uint8_t tp = static_cast<uint8_t>(type);
  out.append(reinterpret_cast<const char*>(&tp), sizeof(tp));
}

void AppendCrc(std::string& out, uint32_t crc) {
  out.append(reinterpret_cast<const char*>(&crc), sizeof(crc));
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
  std::string out{}, data{};
  AppendRecordType(data, RecordType::kPut);
  uint32_t key_sz = key.size();
  uint32_t value_sz = value.size();
  AppendU32(data, key_sz);
  data.append(key);
  AppendU32(data, value_sz);
  data.append(value);
  uint32_t crc = Crc32c(data);
  AppendCrc(out, crc);
  out.append(data);
  return out;
}

std::string EncodeDelete(const std::string& key) {
  std::string out{}, data{};
  AppendRecordType(data, RecordType::kDelete);
  uint32_t sz = key.size();
  AppendU32(data, sz);
  data.append(key);
  uint32_t crc = Crc32c(data);
  AppendCrc(out, crc);
  out.append(data);
  return out;
}

DecodeResult Decode(const std::string& record, size_t pos) {
  DecodeResult out{};
  uint32_t crc;
  if (!CheckLength(record, pos, sizeof(crc))) return out;
  crc = ReadU32(record, pos);
  pos += sizeof(crc);
  size_t pos_after_crc = pos;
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
  // Check if crc is correct
  if (crc != Crc32c(record.substr(pos_after_crc, pos - pos_after_crc))) {
    out.status = DecodeStatus::kCorrupt;
    return out;
  }
  out.next_pos = pos;
  out.status = DecodeStatus::kSuccess;
  return out;
}

uint32_t Crc32c(const std::string& data) {
  uint32_t crc = 0xFFFFFFFF;
  for (unsigned char byte : data) {
    crc ^= byte;
    for (int i = 0; i < 8; i++) {
      crc = (crc & 1) ? (crc >> 1) ^ 0x82F63B78 : crc >> 1;
    }
  }
  return ~crc;
}
