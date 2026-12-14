#include "array-functions.hpp"
#include <istream>
#include <ostream>

namespace semenets {
  bool readArray(std::istream& input, int* a, long long total)
  {
    for (long long i = 0; i < total; i++) {
      if (!(input >> a[i])) {
        return false;
      }
    }
    return true;
  }

  bool writeArray(std::ostream& output, const int* a, int n, int m)
  {
    const long long total = static_cast< long long >(n) * m;

    output << n << " " << m;

    for (long long i = 0; i < total; i++) {
      output << " " << a[i];
    }

    output << std::endl;
    return static_cast< bool >(output);
  }
}
