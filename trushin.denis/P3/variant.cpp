#include "variant.hpp"
namespace trushin
{
  size_t countGoodStolb(const int* a, size_t y, size_t x)
  {
    size_t count = 0;
    for (size_t j = 0; j < x; ++j)
    {
      bool good = true;
      for (size_t i = 1; i < y; ++i)
      {
        if (a[i * x + j] == a[(i - 1) * x + j])
        {
          good = false;
          break;
        }
      }
      if (good)
      {
        ++count;
      }
    }
    return count;
  }
}
