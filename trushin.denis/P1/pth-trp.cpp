#include "pth-trp.hpp"
#include <limits>
#include <stdexcept>
namespace trushin
{

  int isPif(int a, int b, int c)
  {
    if (a <= 0 || b <= 0 || c <= 0)
    {
      return 0;
    }
    const long long x = a;
    const long long y = b;
    const long long z = c;
    if (z * z == x * x + y * y)
    {
      return 1;
    }
    return 0;
  }

  size_t maxsize()
  {
    return std::numeric_limits< size_t >::max();
  }

  void PthTrp::operator()(int next)
  {
    const int p = isPif(a_, b_, next);
    if (kol_ == 2)
    {
      if (sum_ > maxsize() - p)
      {
        throw std::overflow_error("perepoln");
      }
      sum_ = sum_ + p;
    }
    else
    {
      kol_ = kol_ + 1;
    }
    a_ = b_;
    b_ = next;
  }

  PthTrp::PthTrp():
    a_(0),
    b_(0),
    sum_(0),
    kol_(0)
  {}

  size_t PthTrp::operator()() const
  {
    return sum_;
  }
}
