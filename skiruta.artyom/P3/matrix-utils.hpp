#ifndef MATRIX_UTILS_HPP
#define MATRIX_UTILS_HPP

#include <fstream>

namespace skiruta
{
  constexpr int MAX_MATRIX_SIZE = 100;

  using StaticMatrix = int[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE];

  void safeAllocMatrix(int **&matrix, int width, int height);
  void freeMatrix(int **&matrix, int height);

  void readMatrix(std::ifstream &file, int **matrix, int width, int height);
  void readMatrix(std::ifstream &file, StaticMatrix &matrix, int width, int height);

  void incrMatrix(int **matrix, int width, int height);
  void incrMatrix(StaticMatrix &matrix, int width, int height);

  void transMatrixToFile(std::ofstream &file, int **matrix, int width, int height);
  void transMatrixToFile(std::ofstream &file, const StaticMatrix &matrix, int width, int height);
}

#endif
