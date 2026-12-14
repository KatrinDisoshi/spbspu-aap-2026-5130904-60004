#include "read-char.hpp"
#include <cstddef>
#include <new>

char *maksimov::readChar(std::istream &in)
{
  const std::size_t initialSize = 16;
  std::size_t allocated = initialSize;
  std::size_t count = 0;
  char *line = new char[allocated];
  char c = '\0';
  while (in.get(c) && c != '\n')
  {
    if (count + 1 == allocated)
    {
      char *bigger = nullptr;
      try
      {
        bigger = new char[allocated * 2];
      }
      catch (const std::bad_alloc &)
      {
        delete[] line;
        throw;
      }
      for (std::size_t i = 0; i < count; ++i)
      {
        bigger[i] = line[i];
      }
      delete[] line;
      line = bigger;
      allocated *= 2;
    }
    line[count] = c;
    ++count;
  }
  line[count] = '\0';
  return line;
}
