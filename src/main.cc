#include <cassert>
#include <iostream>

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

  std::cout << "All assertions passed!" << "\n";
}
