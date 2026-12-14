#include "moninc-counter.hpp"

namespace dorofeev {

  MonIncCounter::MonIncCounter():
    prev_(0),
    cur_(0),
    best_(0),
    first_(true)
  {}

  void MonIncCounter::next(int x)
  {
    if (!first_ && x >= prev_) {
      cur_++;
    } else {
      cur_ = 1;
    }
    if (cur_ > best_) {
      best_ = cur_;
    }
    prev_ = x;
    first_ = false;
  }

  std::size_t MonIncCounter::result() const
  {
    return best_;
  }

}
