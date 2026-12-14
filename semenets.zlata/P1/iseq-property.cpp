#include "iseq-property.hpp"

namespace semenets {
  size_t ISeqProperty::operator()() const
  {
    return result();
  }

  void ISeqProperty::operator()(int value)
  {
    next(value);
  }
}
