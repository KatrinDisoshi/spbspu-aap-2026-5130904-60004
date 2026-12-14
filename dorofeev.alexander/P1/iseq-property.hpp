#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

#include <cstddef>

namespace dorofeev {

  struct ISeqProperty {
    std::size_t operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;

  private:
    virtual std::size_t result() const = 0;
    virtual void next(int i) = 0;
  };

}

#endif
