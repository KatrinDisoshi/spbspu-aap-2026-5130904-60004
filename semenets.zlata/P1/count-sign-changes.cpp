#include "count-sign-changes.hpp"

namespace semenets {
  CountSignChanges::CountSignChanges():
    count_(0),
    count_num_(0),
    znak_past_(0),
    znak_new_(0)
  {}

  void CountSignChanges::next(int value)
  {
    ++count_num_;

    if (value > 0) {
      znak_new_ = 1;
    } else {
      znak_new_ = -1;
    }

    if (count_num_ != 1 && znak_new_ != znak_past_) {
      ++count_;
    }

    znak_past_ = znak_new_;
  }

  size_t CountSignChanges::result() const
  {
    return count_;
  }
}
