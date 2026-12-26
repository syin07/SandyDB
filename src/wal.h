#ifndef SANDYDB_WAL_H_
#define SANDYDB_WAL_H_

#include <string>

#include "memtable.h"

void Replay(const std::string& log, MemTable& mt);

#endif  // SANDYDB_WAL_H_
