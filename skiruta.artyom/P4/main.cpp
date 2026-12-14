#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <new>

#include "count-dif-lat.hpp"
#include "read-line.hpp"

int main()
{
  char *text = nullptr;
  std::size_t size = 0;
  try
  {
    text = skiruta::readLine(size);
    if (size == 0)
    {
      std::cerr << "Empty line" << std::endl;
      std::free(text);
      return 1;
    }
    std::cout << skiruta::countDifLat(text, size) << std::endl;
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Memory error" << std::endl;
    std::free(text);
    return 1;
  }
  std::free(text);
  return 0;
}
