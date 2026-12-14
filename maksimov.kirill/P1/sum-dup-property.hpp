#ifndef SUM_DUP_PROPERTY_HPP
#define SUM_DUP_PROPERTY_HPP

#include <cstddef>
#include "seq-property.hpp"

namespace maksimov
{
  class SumDupProperty: public ISeqProperty
  {
  public:
    SumDupProperty();

  private:
    long long pre1_;
    long long pre2_;
    std::size_t count_;
    std::size_t matches_;

    std::size_t getResult() const override;
    void addValue(int value) override;
  };
}

#endif
