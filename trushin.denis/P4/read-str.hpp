#ifndef READ_STR_HPP
#define READ_STR_HPP
#include <cstddef>
#include <istream>
namespace trushin
{
  char* readStr(std::istream& in, size_t& length);
}
#endif
