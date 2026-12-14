#include "DivRem.hpp"
#include <stdexcept>

namespace skiruta
{
  DivRem::DivRem():
    result_(0),
    count_(0),
    prev_(0)
  {}

  size_t DivRem::result() const
  {
    if (count_ < 2)
    {
      throw std::runtime_error("not enough numbers");
    }
    return result_;
  }

  void DivRem::next(int i)
  {
    if (count_ && i % prev_ == 0)
    {
      result_++;
    }
    count_++;
    prev_ = i;
  }
}
