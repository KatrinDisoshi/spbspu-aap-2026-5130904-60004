#include "array-utils.hpp"
#include "lft-bot-cnt.hpp"
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char **argv)
{
  if (argc != 4) {
    std::cerr << "Error: wrong number of arguments\n";
    return 1;
  }

  const int decimalBase = 10;
  char *end = nullptr;
  const long num = std::strtol(argv[1], &end, decimalBase);
  if (*end != '\0' || (num != 1 && num != 2)) {
    std::cerr << "Error: first argument must be 1 or 2\n";
    return 1;
  }

  std::ifstream in(argv[2]);
  if (!in) {
    std::cerr << "Error: cannot open input file\n";
    return 2;
  }

  int rows = 0;
  int cols = 0;
  int *data = nullptr;

  try {
    data = dorofeev::readMatrix(in, rows, cols);

    const int maxFixedSize = 10000;
    const int total = rows * cols;

    if (num == 1 && total > maxFixedSize) {
      dorofeev::freeMatrix(data);
      throw std::runtime_error("matrix too large");
    }

    dorofeev::lftBotCnt(data, rows, cols);

    std::ofstream out(argv[3]);
    if (!out) {
      dorofeev::freeMatrix(data);
      throw std::runtime_error("cannot open output file");
    }

    dorofeev::writeMatrix(out, data, rows, cols);
    dorofeev::freeMatrix(data);

  } catch (const std::bad_alloc &) {
    std::cerr << "Error: not enough memory\n";
    if (data) {
      dorofeev::freeMatrix(data);
    }
    return 2;
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    if (data) {
      dorofeev::freeMatrix(data);
    }
    return 2;
  }

  return 0;
}
