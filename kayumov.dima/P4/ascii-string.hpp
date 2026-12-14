#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace kayumov
{
  class AsciiString
  {
  public:
    AsciiString();
    AsciiString(const char* str);
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    ~AsciiString();

    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;

    const char& operator[](size_t index) const noexcept;

    void insert(size_t index, char ch);
    void erase(size_t index);
    void pushBack(char ch);

    size_t size() const noexcept;
    bool empty() const noexcept;

    const char* data() const noexcept;
    const char* cStr() const noexcept;

    void swap(AsciiString& other) noexcept;

  private:
    size_t size_;
    char* data_;
  };
}

#endif
