#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>
#include "read-char.hpp"
#include "exclude-char.hpp"

int main()
{
  const char *const excluded = "abc";
  char *str = nullptr;
  char *result = nullptr;
  try
  {
    str = maksimov::readChar(std::cin);
    if (str[0] == '\0')
    {
      std::cerr << "No input\n";
      delete[] str;
      return 1;
    }
    const std::size_t size = std::strlen(str) + 1;
    result = new char[size];
    maksimov::excludeChar(str, excluded, result, size);
    std::cout << result << "\n";
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Memory error\n";
    delete[] str;
    delete[] result;
    return 1;
  }
  delete[] str;
  delete[] result;
  return 0;
}
