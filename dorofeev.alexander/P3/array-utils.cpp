#include "array-utils.hpp"
#include <stdexcept>

namespace dorofeev {

  int *readMatrix(std::ifstream &in, int &rows, int &cols)
  {
    if (!(in >> rows >> cols) || rows < 0 || cols < 0) {
      throw std::runtime_error("invalid matrix size");
    }

    const int total = rows * cols;
    int *const data = new int[total];

    for (int i = 0; i < total; ++i) {
      if (!(in >> data[i])) {
        delete[] data;
        throw std::runtime_error("invalid matrix element");
      }
    }

    return data;
  }

  void writeMatrix(std::ofstream &out, const int *m, int rows, int cols)
  {
    const int total = rows * cols;
    out << rows << " " << cols;
    for (int i = 0; i < total; ++i) {
      out << " " << m[i];
    }
    out << "\n";
  }

  void freeMatrix(const int *m)
  {
    delete[] m;
  }
}
