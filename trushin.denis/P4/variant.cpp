#include "variant.hpp"
#include <cstddef>
namespace trushin
{
  int proverka(const char* str) noexcept
  {
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
      if (str[i] == str[i + 1])
      {
        return 1;
      }
    }
    return 0;
  }
}
