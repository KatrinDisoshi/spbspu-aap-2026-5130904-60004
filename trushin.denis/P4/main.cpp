#include <iostream>
#include <cstddef>
#include <new>
#include "read-str.hpp"
#include "variant.hpp"
int main()
{
  size_t length = 0;
  try
  {
    char* const line = trushin::readStr(std::cin, length);
    if (length == 0 && std::cin.eof())
    {
      std::cerr << "no input" << '\n';
      delete[] line;
      return 1;
    }
    if (trushin::proverka(line) == 1)
    {
      std::cout << 1 << '\n';
      delete[] line;
      return 0;
    }
    else
    {
      std::cout << 0 << '\n';
      delete[] line;
      return 0;
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "bad_alloc" << '\n';
    return 1;
  }
}
