#include "string-io.hpp"
#include <utility>

std::istream& kayumov::getline(std::istream& in, AsciiString& str)
{
  in >> std::noskipws;

  AsciiString temp;
  char ch = '\0';

  while ((in >> ch) && (ch != '\n'))
  {
    temp.pushBack(ch);
  }

  in >> std::skipws;
  str = std::move(temp);
  return in;
}
