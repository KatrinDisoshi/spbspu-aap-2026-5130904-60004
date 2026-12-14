#ifndef PTH_TRP_PROPERTY_HPP
#define PTH_TRP_PROPERTY_HPP
#include "seq-property.hpp"
#include "pth-trp.hpp"
namespace trushin
{
  class PthTrpProperty: public ISeqProperty
  {
  private:
    PthTrp counter_;
    size_t result() const override;
    void next(int) override;
  };
}
#endif
