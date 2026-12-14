#include "func.hpp"

namespace yapparov
{
  size_t numRow(const int *data, size_t str, size_t stb)
  {
    size_t best_row = 0;
    size_t best_len = 0;

    for (size_t i = 0; i < str; ++i)
    {
      size_t cur = 0;

      for (size_t j = 0; j < stb; ++j)
      {
        if (j > 0 && data[i * stb + j] == data[i * stb + j - 1])
        {
          ++cur;
        }
        else
        {
          cur = 1;
        }

        if (cur > best_len)
        {
          best_len = cur;
          best_row = i + 1;
        }
      }
    }

    return best_row;
  }
}
