#include "exclude-char.hpp"
#include <cstring>

std::size_t maksimov::excludeChar(const char *source, const char *excluded, char *result, std::size_t result_size)
{
  std::size_t total = 0;
  std::size_t written = 0;
  for (std::size_t i = 0; source[i] != '\0'; ++i)
  {
    const char *const found = std::strchr(excluded, source[i]);
    if (found == nullptr)
    {
      ++total;
      if (written + 1 < result_size)
      {
        result[written] = source[i];
        ++written;
      }
    }
  }
  result[written] = '\0';
  return total;
}
