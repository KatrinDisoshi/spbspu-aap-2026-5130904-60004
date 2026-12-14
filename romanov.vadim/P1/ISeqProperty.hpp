#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

#include <cstddef>

namespace romanov
{

  class ISeqProperty
  {
  public:
    size_t operator()() const
    {
      return result();
    }

    void operator()(int i)
    {
      next(i);
    }

    virtual ~ISeqProperty() = default;

  private:
    virtual size_t result() const = 0;
    virtual void next(int i) = 0;
  };

}

#endif
