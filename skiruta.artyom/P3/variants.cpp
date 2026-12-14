#include "variants.hpp"

#include "matrix-utils.hpp"

namespace skiruta
{
  void runStaticVariant(std::ifstream &file, std::ofstream &out, int width, int height)
  {
    StaticMatrix matrix{};
    readMatrix(file, matrix, width, height);
    incrMatrix(matrix, width, height);
    transMatrixToFile(out, matrix, width, height);
  }

  void runDynamicVariant(std::ifstream &file, std::ofstream &out, int width, int height, int **&matrix)
  {
    safeAllocMatrix(matrix, width, height);
    readMatrix(file, matrix, width, height);
    incrMatrix(matrix, width, height);
    transMatrixToFile(out, matrix, width, height);
  }
}
