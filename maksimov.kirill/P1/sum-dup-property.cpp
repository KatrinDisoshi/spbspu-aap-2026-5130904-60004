#include "sum-dup-property.hpp"
#include <stdexcept>

maksimov::SumDupProperty::SumDupProperty():
  pre1_(0),
  pre2_(0),
  count_(0),
  matches_(0)
{}

std::size_t maksimov::SumDupProperty::getResult() const
{
  const std::size_t min_length = 3;
  if (count_ < min_length)
  {
    throw std::length_error("Error: sequence too short");
  }
  return matches_;
}

void maksimov::SumDupProperty::addValue(int value)
{
  const std::size_t previous_count = 2;
  if (count_ >= previous_count && value == pre1_ + pre2_)
  {
    ++matches_;
  }
  ++count_;
  pre2_ = pre1_;
  pre1_ = value;
}
