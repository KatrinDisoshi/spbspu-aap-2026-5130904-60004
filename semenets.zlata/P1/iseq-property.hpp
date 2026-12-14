#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

#include <cstddef>

namespace semenets {
  struct ISeqProperty {
    size_t operator()() const;
    void operator()(int value);
    virtual ~ISeqProperty() = default;

  private:
    virtual size_t result() const = 0;
    virtual void next(int value) = 0;
  };
}

#endif
