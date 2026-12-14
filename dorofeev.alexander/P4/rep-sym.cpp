#include "rep-sym.hpp"
#include <cstring>

namespace dorofeev {
  char *repSym(char *dest, const char *src)
  {
    std::size_t size = 0;
    dest[0] = '\0';
    for (std::size_t i = 0; src[i] != '\0'; ++i) {
      if (std::strchr(src + i + 1, src[i]) != nullptr && std::strchr(dest, src[i]) == nullptr) {
        dest[size] = src[i];
        ++size;
        dest[size] = '\0';
      }
    }
    return dest;
  }
}
