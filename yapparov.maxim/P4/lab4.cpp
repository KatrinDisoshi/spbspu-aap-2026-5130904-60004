#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>
#include "func.hpp"

int main()
{
  const char str2[] = "def_";
  char *str1 = nullptr;
  char *result = nullptr;

  try
  {
    str1 = yapparov::readLine(std::cin);

    if (str1 == nullptr)
    {
      std::cerr << "failed to read string" << "\n";
      return 1;
    }

    const size_t len1 = std::strlen(str1);
    const size_t len2 = std::strlen(str2);

    result = new char[len1 + len2 + 1];

    yapparov::twoRows(result, str1, str2);
    std::cout << result << "\n";
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "memory error" << "\n";
    delete[] str1;
    delete[] result;
    return 1;
  }

  delete[] str1;
  delete[] result;
  return 0;
}
