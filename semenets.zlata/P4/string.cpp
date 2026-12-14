#include "string.hpp"

#include <cstring>
#include <stdexcept>

namespace semenets {
  String::String():
    data_(new char[1]),
    size_(0)
  {
    data_[0] = '\0';
  }

  String::String(const char *str):
    data_(nullptr),
    size_(std::strlen(str))
  {
    data_ = new char[size_ + 1];

    for (size_t i = 0; i < size_; i++) {
      data_[i] = str[i];
    }

    data_[size_] = '\0';
  }

  String::String(const String &other):
    data_(new char[other.size_ + 1]),
    size_(other.size_)
  {
    for (size_t i = 0; i < size_; i++) {
      data_[i] = other.data_[i];
    }

    data_[size_] = '\0';
  }

  String::String(String &&other) noexcept:
    data_(other.data_),
    size_(other.size_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
  }

  String::~String()
  {
    delete[] data_;
  }

  String &String::operator=(const String &other)
  {
    if (this != &other) {
      char *const s = new char[other.size_ + 1];

      for (size_t i = 0; i < other.size_; i++) {
        s[i] = other.data_[i];
      }

      s[other.size_] = '\0';

      delete[] data_;
      data_ = s;
      size_ = other.size_;
    }

    return *this;
  }

  String &String::operator=(String &&other) noexcept
  {
    if (this != &other) {
      delete[] data_;

      data_ = other.data_;
      size_ = other.size_;

      other.data_ = nullptr;
      other.size_ = 0;
    }

    return *this;
  }

  char &String::operator[](size_t i)
  {
    return data_[i];
  }

  const char &String::operator[](size_t i) const
  {
    return data_[i];
  }

  size_t String::size() const
  {
    return size_;
  }

  const char *String::data() const
  {
    return data_ ? data_ : "";
  }

  String &String::add(size_t pos, const char *str)
  {
    if (pos > size_) {
      throw std::out_of_range("The string length is less then the position");
    }

    const size_t len_str_add = std::strlen(str);
    const size_t len_str = size_ + len_str_add;
    char *const new_str = new char[len_str + 1];

    for (size_t i = 0; i < pos; i++) {
      new_str[i] = data_[i];
    }

    size_t j = 0;

    for (size_t i = pos; i < pos + len_str_add; i++) {
      new_str[i] = str[j];
      ++j;
    }

    size_t k = pos;

    for (size_t i = pos + len_str_add; i < len_str; i++) {
      new_str[i] = data_[k];
      ++k;
    }

    new_str[len_str] = '\0';

    delete[] data_;
    data_ = new_str;
    size_ = len_str;

    return *this;
  }

  String &String::add(size_t pos, char str)
  {
    const char str1[2] = {str, '\0'};
    return add(pos, str1);
  }

  String &String::del(size_t start, size_t end)
  {
    if (start > size_) {
      throw std::out_of_range("The position more than length");
    }

    if (end > size_) {
      end = size_;
    }

    if (end < start) {
      end = start;
    }

    const size_t new_size = size_ - (end - start);
    char *const str = new char[new_size + 1];

    for (size_t i = 0; i < start; i++) {
      str[i] = data_[i];
    }

    size_t j = start;

    for (size_t i = end; i < size_; i++) {
      str[j] = data_[i];
      ++j;
    }

    str[new_size] = '\0';

    delete[] data_;
    data_ = str;
    size_ = new_size;

    return *this;
  }
}
