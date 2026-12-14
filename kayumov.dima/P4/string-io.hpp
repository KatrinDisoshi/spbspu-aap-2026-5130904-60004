#ifndef STRING_IO_HPP
#define STRING_IO_HPP

#include "ascii-string.hpp"
#include <istream>

namespace kayumov
{
  std::istream& getline(std::istream& in, AsciiString& str);
}

#endif
