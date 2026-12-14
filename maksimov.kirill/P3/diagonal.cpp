#include "diagonal.hpp"

long long maksimov::findMinDiagonalSum(int n, int m, const int *data)
{
  const int last_diagonal = n + m - 2;
  long long min_sum = 0;
  bool is_first = true;

  for (int diagonal = 0; diagonal <= last_diagonal && n > 0 && m > 0; ++diagonal)
  {
    long long sum = 0;
    for (int i = 0; i < n; ++i)
    {
      const int j = diagonal - i;
      if (j >= 0 && j < m)
      {
        sum += data[i * m + j];
      }
    }

    if (is_first || sum < min_sum)
    {
      min_sum = sum;
      is_first = false;
    }
  }

  return min_sum;
}
