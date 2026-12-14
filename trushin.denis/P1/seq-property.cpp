#include "seq-property.hpp"

namespace trushin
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
