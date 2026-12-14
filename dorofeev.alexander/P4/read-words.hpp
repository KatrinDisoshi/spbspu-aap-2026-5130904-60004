#ifndef READ_WORDS_HPP
#define READ_WORDS_HPP

#include "read-line.hpp"
#include "string.hpp"
#include <cstddef>
#include <iosfwd>

namespace dorofeev {
  String *readWords(std::istream &in, IsDelimiter is_delim, std::size_t &count);
}

#endif
