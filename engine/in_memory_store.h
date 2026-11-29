#pragma once

#include <vector>
#include <map>
#include <string>

#include "store.h"

// Template: same code serves both games and player profiles
template <typename T>
class InMemoryStore : public Store<T> {
    public:
        // inserts new id or overwrites an existing one using [] (cannot be const)
        Status put(const std::string& id, const T& record) override 
        {
            records_[id] = record;

            return Status::Ok;
        }

        // find instead of [] so it wouldn't insert (const as it doesn't change records_)
        Status get(const std::string& id, T& out) const override
        {
            auto got  = records_.find(id);
            if (got == records_.end()) {
                return Status::NotFound;
            }
            out = got->second;

            return Status::Ok;
        }

        // need to clear first so that the vector does not pass old data (or counts twice)
        Status getAll(std::vector<T>& out) const override
        {
            out.clear();
            for (auto& entry : records_) {
                out.push_back(entry.second);
            }
            
            return Status::Ok;
        }

        // erase returns how many entries were deleted (if 0, none were deleted, therefore NotFound)
        Status remove(const std::string& id) override
        {
            const auto removed = records_.erase(id);
            if (removed > 0) {
                return Status::Ok;
            }

            return Status::NotFound;
        }
    
    private:
        std::map<std::string, T> records_; // ordered, at this scale unordered_map isn't much of an improvement
};