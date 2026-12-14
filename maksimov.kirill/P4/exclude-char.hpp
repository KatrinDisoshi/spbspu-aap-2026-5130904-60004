#ifndef EXCLUDE_CHAR_HPP
#define EXCLUDE_CHAR_HPP

#include <cstddef>

namespace maksimov
{
  std::size_t excludeChar(const char *source, const char *excluded, char *result, std::size_t result_size);
}

#endif
