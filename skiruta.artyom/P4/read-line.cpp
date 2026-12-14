#include "read-line.hpp"

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <new>

namespace skiruta
{
  char *readLine(std::size_t &size)
  {
    char *buf = static_cast< char * >(std::malloc(1));
    if (!buf)
    {
      throw std::bad_alloc();
    }
    char c = 0;
    while (std::cin.get(c) && c != '\n')
    {
      buf[size] = c;
      ++size;
      char *const tmp = static_cast< char * >(std::realloc(buf, size + 1));
      if (!tmp)
      {
        std::free(buf);
        throw std::bad_alloc();
      }
      buf = tmp;
    }
    buf[size] = '\0';
    char *const res = static_cast< char * >(std::malloc(size + 1));
    if (!res)
    {
      std::free(buf);
      throw std::bad_alloc();
    }
    std::strcpy(res, buf);
    std::free(buf);
    return res;
  }
}
