#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "coding.h"
#include "db.h"
#include "memtable.h"
#include "wal.h"

void TestReopen() {
  std::string path{"test.log"};
  std::filesystem::remove(path);

  {
    DB db(path);
    bool ok = db.Put("a", "1");
    assert(ok);
    ok = db.Put("b", "2");
    assert(ok);
    ok = db.Delete("b");
    assert(ok);
  }

  {
    DB db(path);
    std::optional<std::string> res = db.Get("a");
    assert(res.value() == "1");
    res = db.Get("b");
    assert(!res);
  }
}

void TestHalfWrittenRecord() {
  std::string path{"test.log"};
  std::filesystem::remove(path);

  {
    DB db(path);
    bool ok = db.Put("aaa", "abc");
    assert(ok);
  }

  {
    std::ofstream file(path, std::ios::binary | std::ios::app);
    file << EncodePut("a", "1234").substr(0, 5);
  }

  {
    DB db(path);
    bool ok = db.Put("b", "1");
    assert(ok);
  }
  {
    DB db(path);
    assert(db.Get("aaa") == "abc");
    assert(db.Get("b") == "1");
  }
}

void TestNewlineByte() {
  std::string path{"test.log"};
  std::filesystem::remove(path);

  {
    DB db(path);
    bool ok = db.Put("aaa\naaa", "1");
    assert(ok);
    ok = db.Put("b", "2");
    assert(ok);
  }

  {
    DB db(path);
    assert(db.Get("aaa\naaa") == "1");
    assert(db.Get("b") == "2");
  }
}

void TestCrc() { assert(Crc32c("123456789") == 0xE3069283); }

void TestMt() {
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

  assert(EncodeDelete("ab").size() == 11);
  assert(EncodeDelete("ab")[5] == 2);

  assert(EncodePut("aa", "aaa").size() == 18);
  assert(EncodePut("aa", "").size() == 15);
  assert(EncodePut("my key", "hello\nput a 99").size() == 33);
}
void TestDecode() {
  // [4][1][4][1][4][1] [4][1][4][1][4][1] [4][1][4][1][4][1] [4][1][4][1]
  // 15 15 15 10
  // 55

  std::string record = EncodePut("a", "1") + EncodePut("b", "2") +
                       EncodePut("a", "3") + EncodeDelete("b");
  size_t pos = 0;
  std::vector<DecodeResult> decode_results;
  while (pos < record.size()) {
    DecodeResult cur = Decode(record, pos);
    assert(cur.status == DecodeStatus::kSuccess);
    pos = cur.next_pos;
    decode_results.push_back(cur);
  }
  // std::cout << decode_results[0].key << " " <<
  // decode_results[0].value.value()
  //           << "\n";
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

  for (size_t i = 1; i <= record.size(); i++) {
    std::string cut = record.substr(0, i);
    MemTable mt;
    Replay(cut, mt);

    if (i == record.size()) {
      assert(mt.Get("a").value == "3");
      assert(mt.Get("b").status == GetStatus::kDeleted);
    } else if (i >= 45) {
      assert(mt.Get("a").value == "3");
      assert(mt.Get("b").value == "2");
    } else if (i >= 30) {
      assert(mt.Get("a").value == "1");
      assert(mt.Get("b").value == "2");
    } else if (i >= 15) {
      assert(mt.Get("a").value == "1");
      assert(mt.Get("b").status == GetStatus::kNotFound);
    } else {
      assert(mt.Get("a").status == GetStatus::kNotFound);
      assert(mt.Get("b").status == GetStatus::kNotFound);
    }
  }
}

void TestBitFlip() {
  std::string record = EncodePut("a", "2");
  int length = record.size();
  for (int byte = 0; byte < length; byte++) {
    for (int bit = 0; bit < 8; bit++) {
      std::string flipped = record;
      flipped[byte] ^= (1 << bit);
      assert(Decode(flipped, 0).status != DecodeStatus::kSuccess);
    }
  }
}

int main() {
  TestMt();
  TestReopen();
  TestHalfWrittenRecord();
  TestNewlineByte();
  TestCrc();
  TestDecode();
  TestBitFlip();

  std::cout << "All assertions passed!" << "\n";
}
