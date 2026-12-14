#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP

namespace maksimov
{
  void readSize(const char *file_name, int &n, int &m);
  void readElements(const char *file_name, int n, int m, int *data);
}

#endif
