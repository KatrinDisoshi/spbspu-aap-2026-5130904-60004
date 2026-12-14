#include "read-str.hpp"
#include <new>
namespace trushin
{
  char* readStr(std::istream& in, size_t& length)
  {
    length = 0;
    const size_t v1 = 10;
    size_t v = v1;
    char c = 0;
    char* str = new char[v]{};
    while (in.get(c) && c != '\n')
    {
      if (length + 1 == v)
      {
        try
        {
          char* const str1 = new char[v * 2]{};
          for (size_t i = 0; i < length; ++i)
          {
            str1[i] = str[i];
          }
          delete[] str;
          str = str1;
          v = v * 2;
        }
        catch (const std::bad_alloc&)
        {
          delete[] str;
          throw;
        }
      }
      str[length] = c;
      ++length;
    }
    str[length] = '\0';
    return str;
  }
}
