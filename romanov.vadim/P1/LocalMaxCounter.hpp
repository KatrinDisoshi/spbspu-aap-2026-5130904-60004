#ifndef LOCAL_MAX_COUNTER_HPP
#define LOCAL_MAX_COUNTER_HPP

#include <cstddef>
#include "ISeqProperty.hpp"
namespace romanov
{
  class LocalMaxCounter: public ISeqProperty
  {
  public:
    LocalMaxCounter();
  private:
    size_t result() const override;
    void next(int i) override;

    int first_;
    int second_;
    int third_;
    size_t count_;
    size_t local_max_count_;
  };
}

#endif
