#ifndef STRING_HPP
#define STRING_HPP

#include <cstddef>
#include <stdexcept>

namespace dorofeev {
  class String {
  private:
    char *data_;
    std::size_t size_;
    std::size_t capacity_;

  public:
    String();
    String(const char *str);
    String(const String &other);
    String(String &&other) noexcept;
    ~String();

    String &operator=(const String &other);
    String &operator=(String &&other) noexcept;

    char &operator[](std::size_t index);
    const char &operator[](std::size_t index) const;

    void pushBack(char c);
    void clear();
    void reserve(std::size_t new_capacity);

    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;

    const char *cStr() const;
    const char *data() const;
  };
}

#endif
