#ifndef COUNT_SIGN_CHANGES_HPP
#define COUNT_SIGN_CHANGES_HPP

#include "iseq-property.hpp"

namespace semenets {
  struct CountSignChanges: ISeqProperty {
    CountSignChanges();

  private:
    size_t result() const override;
    void next(int value) override;

    int count_;
    int count_num_;
    int znak_past_;
    int znak_new_;
  };
}

#endif
