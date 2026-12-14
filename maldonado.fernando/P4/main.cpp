#include <cctype>
#include <cstddef>
#include <iostream>
#include <new>

namespace maldonado {
  char *readLine(std::istream &in)
  {
    const std::size_t initial_cap = 16;
    std::size_t cap = initial_cap;
    std::size_t len = 0;
    char *buf = new char[cap];
    char ch = 0;

    while (in.get(ch) && ch != '\n') {
      if (len + 1 >= cap) {
        const std::size_t new_cap = cap * 2;
        char *tmp = nullptr;
        try {
          tmp = new char[new_cap];
        } catch (const std::bad_alloc &) {
          delete[] buf;
          throw;
        }
        for (std::size_t i = 0; i < len; ++i) {
          tmp[i] = buf[i];
        }
        delete[] buf;
        buf = tmp;
        cap = new_cap;
      }
      buf[len] = ch;
      ++len;
    }

    if (len == 0 && in.eof()) {
      delete[] buf;
      return nullptr;
    }

    buf[len] = '\0';
    return buf;
  }

  char *dgtSnd(char *dest, const char *first, const char *second)
  {
    std::size_t k = 0;
    for (std::size_t i = 0; first[i] != '\0'; ++i) {
      dest[k] = first[i];
      ++k;
    }
    for (std::size_t i = 0; second[i] != '\0'; ++i) {
      if (std::isdigit(static_cast< unsigned char >(second[i])) != 0) {
        dest[k] = second[i];
        ++k;
      }
    }
    dest[k] = '\0';
    return dest;
  }
}

int main()
{
  const char *const second = "g1h2k";
  char *first = nullptr;
  char *result = nullptr;

  try {
    first = maldonado::readLine(std::cin);
    if (first == nullptr) {
      std::cerr << "Error: failed to read string\n";
      return 1;
    }

    std::size_t len1 = 0;
    while (first[len1] != '\0') {
      ++len1;
    }

    std::size_t len2 = 0;
    while (second[len2] != '\0') {
      ++len2;
    }

    result = new char[len1 + len2 + 1];
    maldonado::dgtSnd(result, first, second);
    std::cout << result << '\n';
  } catch (const std::bad_alloc &) {
    std::cerr << "Error: memory allocation failed\n";
    delete[] first;
    delete[] result;
    return 1;
  }

  delete[] first;
  delete[] result;
  return 0;
}
