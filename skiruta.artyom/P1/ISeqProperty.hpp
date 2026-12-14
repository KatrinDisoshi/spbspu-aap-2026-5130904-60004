#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

#include <cstddef>

namespace skiruta
{
  struct ISeqProperty
  {
    size_t operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;

  private:
    virtual size_t result() const = 0;
    virtual void next(int i) = 0;
  };
}
#endif
