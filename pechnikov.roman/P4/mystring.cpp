#include "mystring.hpp"

namespace pechnikov
{
  String::String():
    data_(new char[1]),
    size_(0)
  {
    data_[0] = '\0';
  }
  String::String(const char* str):
    data_(nullptr),
    size_(0)
  {
    if (!str)
    {
      size_ = 0;
      data_ = new char[1];
      data_[0] = '\0';
    }
    else
    {
      for (; str[size_] != '\0'; ++size_)
      {
      }
      data_ = new char[size_ + 1];
      for (size_t i = 0; i < size_; i++)
      {
        data_[i] = str[i];
      }
      data_[size_] = '\0';
    }
  }
  String::String(const String& str):
    data_(new char[str.size_ + 1]),
    size_(str.size_)
  {
    for (size_t i = 0; i < size_; i++)
    {
      data_[i] = str[i];
    }
    data_[size_] = '\0';
  }
  String::String(String&& str) noexcept:
    data_(str.data_),
    size_(str.size_)
  {
    str.data_ = nullptr;
    str.size_ = 0;
  }
  String& String::operator=(const String& str)
  {
    char* const new_data = new char[str.size_ + 1];
    size_ = str.size_;
    for (size_t i = 0; i < size_; i++)
    {
      new_data[i] = str[i];
    }
    new_data[size_] = '\0';
    delete[] data_;
    data_ = new_data;
    return *this;
  }
  String& String::operator=(String&& str) noexcept
  {
    delete[] data_;
    data_ = str.data_;
    size_ = str.size_;
    str.data_ = nullptr;
    str.size_ = 0;
    return *this;
  }
  String::~String()
  {
    delete[] data_;
    data_ = nullptr;
  }

  void String::add(size_t ind, char c)
  {
    if (ind > size_)
    {
      throw std::out_of_range("add index out of range");
    }
    char* const new_data = new char[size_ + 2];
    for (size_t i = 0; i < ind; i++)
    {
      new_data[i] = data_[i];
    }
    new_data[ind] = c;
    for (size_t i = ind; i < size_; i++)
    {
      new_data[i + 1] = data_[i];
    }
    new_data[size_ + 1] = '\0';
    delete[] data_;
    data_ = new_data;
    size_++;
  }
  void String::add(size_t ind, const char* s)
  {
    if (ind > size_)
    {
      throw std::out_of_range("add index out of range");
    }
    if (!s)
    {
      return;
    }
    String str = s;
    const size_t dop = str.size();
    char* const new_data = new char[size_ + dop + 1];
    for (size_t i = 0; i < ind; i++)
    {
      new_data[i] = data_[i];
    }
    for (size_t i = 0; i < dop; i++)
    {
      new_data[ind + i] = str[i];
    }
    for (size_t i = ind; i < size_; i++)
    {
      new_data[dop + i] = data_[i];
    }
    new_data[size_ + dop] = '\0';
    delete[] data_;
    data_ = new_data;
    size_ += dop;
  }

  void String::del(size_t ind)
  {
    if (ind >= size_)
    {
      throw std::out_of_range("del index out of range");
    }
    char* const new_data = new char[size_];
    for (size_t i = 0; i < ind; i++)
    {
      new_data[i] = data_[i];
    }
    for (size_t i = ind + 1; i < size_; i++)
    {
      new_data[i - 1] = data_[i];
    }
    new_data[size_ - 1] = '\0';
    delete[] data_;
    data_ = new_data;
    size_--;
  }

  void String::del(size_t ind1, size_t ind2)
  {
    if (ind1 >= size_)
    {
      throw std::out_of_range("del index out of range");
    }
    if (ind1 > ind2)
    {
      throw std::invalid_argument("del ind2 > ind1 incorrect");
    }
    if (ind2 >= size_)
    {
      throw std::invalid_argument("del ind2 > sizestr incorrect");
    }
    char* const new_data = new char[size_ - (ind2 - ind1 + 1) + 1];
    for (size_t i = 0; i < ind1; i++)
    {
      new_data[i] = data_[i];
    }
    for (size_t i = ind2 + 1; i < size_; i++)
    {
      new_data[i - (ind2 - ind1 + 1)] = data_[i];
    }
    new_data[size_ - (ind2 - ind1 + 1)] = '\0';
    delete[] data_;
    data_ = new_data;
    size_ -= ind2 - ind1 + 1;
  }

  char& String::operator[](size_t i)
  {
    return data_[i];
  }
  const char& String::operator[](size_t i) const
  {
    return data_[i];
  }

  size_t String::size() const
  {
    return size_;
  }

  const char* String::data() const
  {
    return data_ ? data_ : "";
  }

}
