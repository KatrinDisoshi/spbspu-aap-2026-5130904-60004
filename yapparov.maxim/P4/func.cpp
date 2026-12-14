#include "func.hpp"
#include <cstddef>
#include <new>

namespace yapparov
{
  char *readLine(std::istream &in)
  {
    const size_t per_size = 16;
    size_t size = per_size;
    size_t len = 0;
    char *str = new char[size];
    char symb = 0;

    while (in.get(symb) && symb != '\n')
    {
      if (len + 1 >= size)
      {
        const size_t new_size = size * 2;
        char *temp = nullptr;
        try
        {
          temp = new char[new_size];
        }
        catch (const std::bad_alloc &)
        {
          delete[] str;
          throw;
        }

        for (size_t i = 0; i < len; ++i)
        {
          temp[i] = str[i];
        }

        delete[] str;
        str = temp;
        size = new_size;
      }

      str[len++] = symb;
    }

    if (len == 0 && in.eof())
    {
      delete[] str;
      return nullptr;
    }

    str[len] = '\0';
    return str;
  }

  char *twoRows(char *newstr, const char *str1, const char *str2)
  {
    int i = 0, j = 0, k = 0;

    while (str1[i] != '\0' && str2[j] != '\0')
    {
      newstr[k++] = str1[i++];
      newstr[k++] = str2[j++];
    }

    while (str1[i] != '\0')
    {
      newstr[k++] = str1[i++];
    }

    while (str2[j] != '\0')
    {
      newstr[k++] = str2[j++];
    }

    newstr[k] = '\0';
    return newstr;
  }
}
