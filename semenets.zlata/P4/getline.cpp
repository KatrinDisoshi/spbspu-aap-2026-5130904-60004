#include "getline.hpp"

#include <new>

namespace semenets {
  std::istream &getLine(std::istream &in, String &str)
  {
    const size_t i_size = 16;
    size_t izn_size = i_size;
    size_t size = 0;

    char *buf = new char[izn_size];
    char c = 0;

    while (in.get(c) && c != '\n') {
      if (size + 1 == izn_size) {
        izn_size *= 2;
        char *more_big = nullptr;

        try {
          more_big = new char[izn_size];
        } catch (const std::bad_alloc &) {
          delete[] buf;
          throw;
        }

        for (size_t i = 0; i < size; i++) {
          more_big[i] = buf[i];
        }

        delete[] buf;
        buf = more_big;
      }

      buf[size] = c;
      ++size;
    }

    if (size == 0 && in.fail()) {
      delete[] buf;
      return in;
    }

    if (in.eof()) {
      in.clear();
    }

    buf[size] = '\0';

    delete[] str.data_;
    str.data_ = buf;
    str.size_ = size;

    return in;
  }
}
