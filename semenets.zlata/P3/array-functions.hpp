#ifndef ARRAY_FUNCTIONS_HPP
#define ARRAY_FUNCTIONS_HPP

#include <iosfwd>

namespace semenets {
  bool readArray(std::istream& input, int* a, long long total);
  bool writeArray(std::ostream& output, const int* a, int n, int m);
}

#endif
