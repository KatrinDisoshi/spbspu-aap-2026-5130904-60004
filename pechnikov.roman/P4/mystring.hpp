#ifndef MYSTRING_HPP
#define MYSTRING_HPP
#include <stdexcept>
#include <cstddef>

namespace pechnikov
{
  class String
  {
  private:
    char* data_;
    size_t size_;
  public:
    String();
    String(const char*);
    String(const String&);
    String(String&&) noexcept;
    String& operator=(const String&);
    String& operator=(String&&) noexcept;
    ~String();

    void add(size_t, char);
    void add(size_t, const char*);
    void del(size_t);
    void del(size_t, size_t);

    char& operator[](size_t);
    const char& operator[](size_t) const;
    const char* data() const;
    size_t size() const;

    friend std::ostream& operator<<(std::ostream& out, const String& s);
  };
}

#endif
