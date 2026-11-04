// store.h — persistence.
// Staff-provided interface. Implement it; do not modify it.
//
// One template serves both record types:
//   Store<GameRecord>     — id is record.gameId
//   Store<PlayerProfile>  — id is profile.name
//
// Implementations: InMemoryStore (what unit tests inject), LocalFileStore
// (own on-disk format, survives a restart, no third-party libraries), and
// CloudStore (the staff REST API; the one place third-party HTTP and JSON
// libraries are allowed). The composition root in main decides which one
// runs; nothing else names a concrete store.

#ifndef EC327_STORE_H
#define EC327_STORE_H

#include <string>
#include <vector>

#include "game_types.h"

template <typename T>
class Store {
 public:
  virtual ~Store() = default;

  // Inserts, or overwrites if `id` already exists.
  virtual Status put(const std::string& id, const T& record) = 0;

  // NotFound if absent; on Ok, `out` holds the record.
  virtual Status get(const std::string& id, T& out) const = 0;

  // Every record, any order. An empty store yields Ok and an empty vector.
  virtual Status getAll(std::vector<T>& out) const = 0;

  // NotFound if absent.
  virtual Status remove(const std::string& id) = 0;
};

#endif  // EC327_STORE_H
