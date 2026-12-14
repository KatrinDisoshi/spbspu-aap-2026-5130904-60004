#include "string.hpp"
#include <cstring>
#include <algorithm>

namespace dorofeev {
  constexpr std::size_t initial_capacity = 16;
  String::String():
    data_(new char[1]{'\0'}),
    size_(0),
    capacity_(1)
  {}

  String::String(const char *str)
  {
    if (!str) {
      data_ = new char[1]{'\0'};
      size_ = 0;
      capacity_ = 1;
    } else {
      size_ = std::strlen(str);
      capacity_ = size_ + 1;
      data_ = new char[capacity_];
      std::memcpy(data_, str, size_ + 1);
    }
  }

  String::String(const String &other):
    size_(other.size_),
    capacity_(other.capacity_)
  {
    data_ = new char[capacity_];
    std::memcpy(data_, other.data_, size_ + 1);
  }

  String::String(String &&other) noexcept:
    data_(other.data_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  String::~String()
  {
    delete[] data_;
  }

  String &String::operator=(const String &other)
  {
    if (this != &other) {
      String temp(other);
      std::swap(data_, temp.data_);
      std::swap(size_, temp.size_);
      std::swap(capacity_, temp.capacity_);
    }
    return *this;
  }
  String &String::operator=(String &&other) noexcept
  {
    if (this != &other) {
      delete[] data_;
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  char &String::operator[](std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("String index out of range");
    }
    return data_[index];
  }

  const char &String::operator[](std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("String index out of range");
    }
    return data_[index];
  }

  void String::pushBack(char c)
  {
    if (size_ + 1 >= capacity_) {
      reserve(capacity_ == 0 ? initial_capacity : capacity_ * 2);
    }
    data_[size_] = c;
    ++size_;
    data_[size_] = '\0';
  }

  void String::clear()
  {
    size_ = 0;
    if (capacity_ > 0) {
      data_[0] = '\0';
    }
  }

  void String::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_) {
      return;
    }
    char *const new_data = new char[new_capacity];
    if (data_) {
      std::memcpy(new_data, data_, size_ + 1);
      delete[] data_;
    } else {
      new_data[0] = '\0';
    }
    data_ = new_data;
    capacity_ = new_capacity;
  }

  std::size_t String::size() const
  {
    return size_;
  }

  std::size_t String::capacity() const
  {
    return capacity_;
  }

  bool String::empty() const
  {
    return size_ == 0;
  }

  const char *String::cStr() const
  {
    return data_;
  }

  const char *String::data() const
  {
    return data_;
  }
}
