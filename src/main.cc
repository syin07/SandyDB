#include <cassert>
#include <iostream>
#include <vector>

#include "coding.h"
#include "memtable.h"

int main() {
  MemTable mt;

  mt.Put("a", "1");
  mt.Put("b", "2");
  mt.Put("a", "3");
  mt.Delete("b");
  mt.Put("c", "5");

  GetResult result = mt.Get("a");
  assert(result.status == GetStatus::kFound && result.value == "3");
  result = mt.Get("b");
  assert(result.status == GetStatus::kDeleted);

  mt.Delete("z");
  result = mt.Get("z");
  assert(result.status == GetStatus::kDeleted);

  mt.Put("z", "0");
  result = mt.Get("z");
  assert(result.status == GetStatus::kFound);

  mt.Put("e", "");
  result = mt.Get("e");
  assert(result.status == GetStatus::kFound && result.value == "");

  result = mt.Get("k");
  assert(result.status == GetStatus::kNotFound);

  mt.Delete("b");
  result = mt.Get("b");
  assert(result.status == GetStatus::kDeleted);

  assert(EncodeDelete("ab").size() == 7);
  assert(EncodeDelete("ab")[1] == 2);

  assert(EncodePut("aa", "aaa").size() == 14);
  assert(EncodePut("aa", "").size() == 11);
  assert(EncodePut("my key", "hello\nput a 99").size() == 29);

  std::string record = EncodePut("a", "1") + EncodePut("b", "2") +
                       EncodePut("a", "3") + EncodeDelete("b");
  size_t pos = 0;
  std::vector<DecodeResult> decode_results;
  while (pos < record.size()) {
    DecodeResult cur = Decode(record, pos);
    pos = cur.next_pos;
    decode_results.push_back(cur);
  }
  std::cout << decode_results[0].key << " " << decode_results[0].value.value()
            << "\n";
  assert(decode_results[0].type == RecordType::kPut &&
         decode_results[0].key == "a" &&
         decode_results[0].value.value() == "1");
  assert(decode_results[1].type == RecordType::kPut &&
         decode_results[1].key == "b" &&
         decode_results[1].value.value() == "2");
  assert(decode_results[2].type == RecordType::kPut &&
         decode_results[2].key == "a" &&
         decode_results[2].value.value() == "3");
  assert(decode_results[3].type == RecordType::kDelete &&
         decode_results[3].key == "b" &&
         decode_results[3].value == std::nullopt);

  std::cout << "All assertions passed!" << "\n";
}
