#ifndef MONINC_COUNTER_HPP
#define MONINC_COUNTER_HPP

#include "iseq-property.hpp"
#include <cstddef>

namespace dorofeev {

  class MonIncCounter: public ISeqProperty {
  private:
    int prev_;
    std::size_t cur_;
    std::size_t best_;
    bool first_;

  public:
    MonIncCounter();

  private:
    std::size_t result() const override;
    void next(int i) override;
  };

}

#endif
