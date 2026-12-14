#include "spiral-decrease.hpp"

namespace semenets {
  void spiralDecrease(int* a, int n, int m)
  {
    int i = 0;
    int i1 = n - 1;
    int j = 0;
    int j1 = m - 1;
    int z = 1;

    while (i <= i1 && j <= j1) {
      for (int k = j; k <= j1; k++) {
        a[i * m + k] -= z;
        ++z;
      }
      ++i;

      for (int p = i; p <= i1; p++) {
        a[p * m + j1] -= z;
        ++z;
      }
      --j1;

      if (i <= i1) {
        for (int l = j1; l >= j; l--) {
          a[i1 * m + l] -= z;
          ++z;
        }
        --i1;
      }

      if (j <= j1) {
        for (int q = i1; q >= i; q--) {
          a[q * m + j] -= z;
          ++z;
        }
        ++j;
      }
    }
  }
}
