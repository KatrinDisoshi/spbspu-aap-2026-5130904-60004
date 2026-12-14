#ifndef DIV_REM_HPP
#define DIV_REM_HPP

#include "ISeqProperty.hpp"

namespace skiruta
{
  struct DivRem: public ISeqProperty
  {
    DivRem();

  private:
    size_t result_;
    size_t count_;
    int prev_;

    size_t result() const override;
    void next(int i) override;
  };
}
#endif
