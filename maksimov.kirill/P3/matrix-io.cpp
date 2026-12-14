#include "matrix-io.hpp"
#include <fstream>
#include <stdexcept>

void maksimov::readSize(const char *file_name, int &n, int &m)
{
  std::ifstream file(file_name);
  if (!file)
  {
    throw std::runtime_error("Error open file");
  }

  if (!(file >> n >> m))
  {
    throw std::runtime_error("Cannot read matrix size");
  }

  if (n < 0 || m < 0)
  {
    throw std::length_error("Matrix very small");
  }
}

void maksimov::readElements(const char *file_name, int n, int m, int *data)
{
  std::ifstream file(file_name);
  if (!file)
  {
    throw std::runtime_error("Error open file");
  }

  int header_n = 0;
  int header_m = 0;
  if (!(file >> header_n >> header_m))
  {
    throw std::runtime_error("Cannot read matrix size");
  }

  for (int i = 0; i < n; ++i)
  {
    for (int j = 0; j < m; ++j)
    {
      if (!(file >> data[i * m + j]))
      {
        throw std::runtime_error("Cannot read matrix element");
      }
    }
  }
}
