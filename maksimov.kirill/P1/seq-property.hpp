#ifndef SEQ_PROPERTY_HPP
#define SEQ_PROPERTY_HPP

#include <cstddef>

namespace maksimov
{
  struct ISeqProperty
  {
  public:
    virtual ~ISeqProperty() = default;

    std::size_t operator()() const;
    void operator()(int value);

  private:
    virtual std::size_t getResult() const = 0;
    virtual void addValue(int value) = 0;
  };
}

#endif
