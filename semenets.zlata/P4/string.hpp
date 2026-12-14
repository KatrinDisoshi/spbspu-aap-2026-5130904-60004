#ifndef STRING_HPP
#define STRING_HPP
#include <cstddef>
#include <iosfwd>
namespace semenets {
  class String {
    char* data_;
    size_t size_;

  public:
    String();
    String(const char* str);
    String(const String& other);
    String(String&& other) noexcept;
    ~String();

    size_t size() const;
    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    char& operator[](size_t i);
    const char& operator[](size_t i) const;
    const char* data() const;

    String& add(size_t pos, const char* str);
    String& add(size_t pos, char str);
    String& del(size_t start, size_t end);

    friend std::istream& getLine(std::istream& in, String& str);
  };
}
#endif
