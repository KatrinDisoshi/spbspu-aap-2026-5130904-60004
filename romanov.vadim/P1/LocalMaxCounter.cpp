#include "LocalMaxCounter.hpp"
#include <stdexcept>

namespace romanov
{

  LocalMaxCounter::LocalMaxCounter():
    first_(0),
    second_(0),
    third_(0),
    count_(0),
    local_max_count_(0)
  {}

  void LocalMaxCounter::next(int i)
  {
    first_ = second_;
    second_ = third_;
    third_ = i;
    count_++;

    if (count_ >= 3 && second_ > first_ && second_ > third_)
    {
      local_max_count_++;
    }
  }

  size_t LocalMaxCounter::result() const
  {
    if (count_ == 0)
    {
      throw std::logic_error("Empty sequence, cant define number of local maximums");
    }
    return local_max_count_;
  }

}
