#include "matrix-utils.hpp"

#include <new>

namespace skiruta
{
  template< typename Matrix >
  static void readMatrixImpl(std::ifstream &file, Matrix &matrix, int width, int height)
  {
    for (int i = 0; i < height; ++i)
    {
      for (int j = 0; j < width; ++j)
      {
        file >> matrix[i][j];
        if (file.fail())
        {
          throw std::bad_alloc();
        }
      }
    }
  }

  template< typename Matrix >
  static void incrMatrixImpl(Matrix &matrix, int width, int height)
  {
    int top = 0;
    int bottom = height - 1;
    int left = 0;
    int right = width - 1;
    int inc = 1;
    while (top <= bottom && left <= right)
    {
      for (int i = top; i <= bottom; ++i)
      {
        matrix[i][left] += inc++;
      }
      ++left;
      for (int j = left; j <= right; ++j)
      {
        matrix[bottom][j] += inc++;
      }
      --bottom;
      if (left <= right)
      {
        for (int i = bottom; i >= top; --i)
        {
          matrix[i][right] += inc++;
        }
      }
      --right;
      if (top <= bottom)
      {
        for (int j = right; j >= left; --j)
        {
          matrix[top][j] += inc++;
        }
      }
      ++top;
    }
  }

  template< typename Matrix >
  static void transMatrixToFileImpl(std::ofstream &file, const Matrix &matrix, int width, int height)
  {
    file << width << " " << height;
    for (int i = 0; i < height; ++i)
    {
      for (int j = 0; j < width; ++j)
      {
        file << " " << matrix[i][j];
      }
    }
    file << "\n";
  }

  void safeAllocMatrix(int **&matrix, int width, int height)
  {
    matrix = new int *[height]();
    for (int i = 0; i < height; ++i)
    {
      matrix[i] = new int[width];
    }
  }

  void freeMatrix(int **&matrix, int height)
  {
    if (matrix)
    {
      for (int i = 0; i < height; ++i)
      {
        delete[] matrix[i];
      }
      delete[] matrix;
      matrix = nullptr;
    }
  }

  void readMatrix(std::ifstream &file, int **matrix, int width, int height)
  {
    readMatrixImpl(file, matrix, width, height);
  }

  void readMatrix(std::ifstream &file, StaticMatrix &matrix, int width, int height)
  {
    readMatrixImpl(file, matrix, width, height);
  }

  void incrMatrix(int **matrix, int width, int height)
  {
    incrMatrixImpl(matrix, width, height);
  }

  void incrMatrix(StaticMatrix &matrix, int width, int height)
  {
    incrMatrixImpl(matrix, width, height);
  }

  void transMatrixToFile(std::ofstream &file, int **const matrix, int width, int height)
  {
    transMatrixToFileImpl(file, matrix, width, height);
  }

  void transMatrixToFile(std::ofstream &file, const StaticMatrix &matrix, int width, int height)
  {
    transMatrixToFileImpl(file, matrix, width, height);
  }
}
