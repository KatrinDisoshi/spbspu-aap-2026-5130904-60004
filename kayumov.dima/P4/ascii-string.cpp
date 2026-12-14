#include "ascii-string.hpp"
#include <cstring>
#include <stdexcept>
#include <utility>

namespace
{
  const size_t EXTRA_SPACE = 2;
}

kayumov::AsciiString::AsciiString():
  size_(0),
  data_(new char[1])
{
  data_[0] = '\0';
}

kayumov::AsciiString::AsciiString(const char* str):
  size_(str ? std::strlen(str) : 0),
  data_(new char[size_ + 1])
{
  if (str)
  {
    std::memcpy(data_, str, size_ + 1);
  }
  else
  {
    data_[0] = '\0';
  }
}

kayumov::AsciiString::AsciiString(const AsciiString& other):
  size_(other.size_),
  data_(new char[size_ + 1])
{
  std::memcpy(data_, other.data_, size_ + 1);
}

kayumov::AsciiString::AsciiString(AsciiString&& other) noexcept:
  size_(other.size_),
  data_(other.data_)
{
  other.size_ = 0;
  other.data_ = nullptr;
}

kayumov::AsciiString::~AsciiString()
{
  delete[] data_;
}

kayumov::AsciiString& kayumov::AsciiString::operator=(const AsciiString& other)
{
  if (this != &other)
  {
    AsciiString temp(other);
    swap(temp);
  }
  return *this;
}

kayumov::AsciiString& kayumov::AsciiString::operator=(AsciiString&& other) noexcept
{
  if (this != &other)
  {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    swap(other);
  }
  return *this;
}

const char& kayumov::AsciiString::operator[](size_t index) const noexcept
{
  return data_[index];
}

void kayumov::AsciiString::insert(size_t index, char ch)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  char* const new_data = new char[size_ + EXTRA_SPACE];
  for (size_t i = 0; i < index; ++i)
  {
    new_data[i] = data_[i];
  }
  new_data[index] = ch;
  for (size_t i = index; i < size_; ++i)
  {
    new_data[i + 1] = data_[i];
  }
  new_data[size_ + 1] = '\0';

  delete[] data_;
  data_ = new_data;
  ++size_;
}

void kayumov::AsciiString::erase(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  char* const new_data = new char[size_];
  for (size_t i = 0; i < index; ++i)
  {
    new_data[i] = data_[i];
  }
  for (size_t i = index + 1; i < size_; ++i)
  {
    new_data[i - 1] = data_[i];
  }
  new_data[size_ - 1] = '\0';

  delete[] data_;
  data_ = new_data;
  --size_;
}

void kayumov::AsciiString::pushBack(char ch)
{
  insert(size_, ch);
}

size_t kayumov::AsciiString::size() const noexcept
{
  return size_;
}

bool kayumov::AsciiString::empty() const noexcept
{
  return size_ == 0;
}

const char* kayumov::AsciiString::data() const noexcept
{
  return data_;
}

const char* kayumov::AsciiString::cStr() const noexcept
{
  return data_ ? data_ : "";
}

void kayumov::AsciiString::swap(AsciiString& other) noexcept
{
  std::swap(size_, other.size_);
  std::swap(data_, other.data_);
}
