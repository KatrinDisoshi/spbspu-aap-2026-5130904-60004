#include "iseq-property.hpp"

namespace dorofeev {

  std::size_t ISeqProperty::operator()() const
  {
    return result();
  }

  void ISeqProperty::operator()(int i)
  {
    next(i);
  }

}
