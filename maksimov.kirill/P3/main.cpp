#include <iostream>
#include <exception>
#include <fstream>
#include <stdexcept>
#include "matrix-io.hpp"
#include "diagonal.hpp"

int main(int argc, char *argv[])
{
  const int expectedArgc = 4;
  const int maxStackSize = 10000;

  if (argc != expectedArgc)
  {
    std::cerr << "Wrong number of arguments" << '\n';
    return 1;
  }

  if ((argv[1][0] != '1' && argv[1][0] != '2') || argv[1][1] != '\0')
  {
    std::cerr << "Number must be 1 or 2" << '\n';
    return 1;
  }

  const char num = argv[1][0];
  int n = 0;
  int m = 0;
  int stack[maxStackSize] = {};
  int *heap = nullptr;
  int *data = nullptr;

  try
  {
    maksimov::readSize(argv[2], n, m);

    long long total = n;
    total *= m;

    if (num == '1')
    {
      if (total > maxStackSize)
      {
        throw std::length_error("Matrix is too big for stack array");
      }
      data = stack;
    }
    else
    {
      heap = new int[total];
      data = heap;
    }

    maksimov::readElements(argv[2], n, m, data);
    const long long result = maksimov::findMinDiagonalSum(n, m, data);

    std::ofstream file(argv[3]);
    if (!file)
    {
      throw std::runtime_error("Error open output file");
    }
    file << result << '\n';

    delete[] heap;
    return 0;
  }
  catch (const std::exception &e)
  {
    delete[] heap;
    std::cerr << e.what() << '\n';
    return 2;
  }
}
