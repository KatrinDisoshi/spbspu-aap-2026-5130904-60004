#include "seq-property.hpp"

std::size_t maksimov::ISeqProperty::operator()() const
{
  return getResult();
}

void maksimov::ISeqProperty::operator()(int value)
{
  addValue(value);
}
