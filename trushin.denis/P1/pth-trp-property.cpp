#include "pth-trp-property.hpp"

namespace trushin
{
  size_t PthTrpProperty::result() const
  {
    return counter_();
  }

  void PthTrpProperty::next(int i)
  {
    counter_(i);
  }
}
