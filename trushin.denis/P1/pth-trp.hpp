#ifndef PTH_TRP_HPP
#define PTH_TRP_HPP
#include <cstddef>
namespace trushin
{
  class PthTrp
  {
  private:
    int a_;
    int b_;
    size_t sum_;
    int kol_;
  public:
    PthTrp();
    void operator()(int next);
    size_t operator()() const;
  };
}
#endif

