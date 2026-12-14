#ifndef SEQ_PROPERTY_HPP
#define SEQ_PROPERTY_HPP
#include <cstddef>
namespace trushin
{
  class ISeqProperty
  {
  private:
    virtual size_t result() const = 0;
    virtual void next(int i) = 0;
  public:
    virtual ~ISeqProperty() = default;
    size_t operator()() const;
    void operator()(int i);
  };
}
#endif
