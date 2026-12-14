#include "ISeqProperty.hpp"

namespace skiruta
{
  size_t ISeqProperty::operator()() const
  {
    return result();
  }
  void ISeqProperty::operator()(int i)
  {
    next(i);
  }
}
