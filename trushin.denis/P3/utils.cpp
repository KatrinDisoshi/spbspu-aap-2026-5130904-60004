#include "utils.hpp"
#include <cstddef>
namespace trushin
{
  bool number(const char* str, int& num)
  {
    int result = 0;
    if (str[0] == '\0')
    {
      return false;
    }
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
      if (str[i] < '0' || str[i] > '9')
      {
        return false;
      }
    }
    for (size_t i = 0; str[i] != '\0'; ++i)
    {
      result = result * 10 + (str[i] - '0');
      if (result > 2)
      {
        return false;
      }
    }
    num = result;
    return true;
  }
}
