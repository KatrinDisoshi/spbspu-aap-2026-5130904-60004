#include <cstddef>
#include <iostream>
#include <stdexcept>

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

  class SumDupProperty: public ISeqProperty
  {
  public:
    SumDupProperty();

  private:
    long long pre1_;
    long long pre2_;
    std::size_t count_;
    std::size_t matches_;

    std::size_t getResult() const override;
    void addValue(int value) override;
  };
}

std::size_t maksimov::ISeqProperty::operator()() const
{
  return getResult();
}

void maksimov::ISeqProperty::operator()(int value)
{
  addValue(value);
}

maksimov::SumDupProperty::SumDupProperty():
  pre1_(0),
  pre2_(0),
  count_(0),
  matches_(0)
{}

std::size_t maksimov::SumDupProperty::getResult() const
{
  const std::size_t min_length = 3;
  if (count_ < min_length)
  {
    throw std::length_error("Error: sequence too short");
  }
  return matches_;
}

void maksimov::SumDupProperty::addValue(int value)
{
  const std::size_t previous_count = 2;
  if (count_ >= previous_count && value == pre1_ + pre2_)
  {
    ++matches_;
  }
  ++count_;
  pre2_ = pre1_;
  pre1_ = value;
}

int main()
{
  try
  {
    maksimov::SumDupProperty property;
    while (true)
    {
      int num = 0;
      if (!(std::cin >> num))
      {
        std::cerr << "Error: invalid input format\n";
        return 1;
      }
      if (num == 0)
      {
        break;
      }
      property(num);
    }
    std::cout << property() << "\n";
  }
  catch (const std::length_error& e)
  {
    std::cerr << e.what() << "\n";
    return 2;
  }
  return 0;
}
