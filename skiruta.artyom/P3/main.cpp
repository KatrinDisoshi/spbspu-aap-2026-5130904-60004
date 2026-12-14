#include <cstring>
#include <fstream>
#include <iostream>
#include <new>
#include <stdexcept>

#include "matrix-utils.hpp"
#include "variants.hpp"

namespace skiruta
{
  constexpr int EXPECTED_ARG_COUNT = 4;
}

int main(int argc, char *argv[])
{
  int **matrix = nullptr;
  int width = 0;
  int height = 0;
  try
  {
    if (argc != skiruta::EXPECTED_ARG_COUNT)
    {
      throw std::runtime_error("Wrong amount of arguments, must be 3");
    }
    std::ifstream file(argv[2]);
    std::ofstream out(argv[3]);
    if (!file.is_open() || !out.is_open())
    {
      throw std::bad_alloc();
    }
    const char *const mode = argv[1];
    if (std::strcmp(mode, "2") && std::strcmp(mode, "1"))
    {
      throw std::runtime_error("Wrong first argument (1 or 2 expected)");
    }
    file >> height >> width;
    if (file.fail() || height < 0 || width < 0)
    {
      throw std::bad_alloc();
    }
    if (!std::strcmp(mode, "1"))
    {
      skiruta::runStaticVariant(file, out, width, height);
    }
    else
    {
      skiruta::runDynamicVariant(file, out, width, height, matrix);
    }
  }
  catch (const std::runtime_error &e)
  {
    std::cerr << e.what() << "\n";
    skiruta::freeMatrix(matrix, height);
    return 1;
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error with memory, matrix or opening file\n";
    skiruta::freeMatrix(matrix, height);
    return 2;
  }
  skiruta::freeMatrix(matrix, height);
  return 0;
}
