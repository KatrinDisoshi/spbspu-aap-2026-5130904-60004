#include "count-dif-lat.hpp"

#include <cctype>
#include <cstring>

namespace skiruta
{
  std::size_t countDifLat(const char *const text, std::size_t size)
  {
    std::size_t count = 0;
    char *const seen = new char[size + 1]();
    for (std::size_t i = 0; i < size; ++i)
    {
      seen[i] = ' ';
      if (!(std::strchr(seen, text[i])) && std::isalpha(static_cast< unsigned char >(text[i])))
      {
        seen[count] = text[i];
        ++count;
      }
    }
    delete[] seen;
    return count;
  }
}
