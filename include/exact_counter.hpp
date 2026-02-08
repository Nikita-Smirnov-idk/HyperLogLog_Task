#pragma once

#include <unordered_set>
#include <string>

class ExactCounter {
public:
    void add(const std::string& x) { set_.insert(x); }
    std::size_t count() const { return set_.size(); }
    void reset() { set_.clear(); }
private:
    std::unordered_set<std::string> set_;
};
