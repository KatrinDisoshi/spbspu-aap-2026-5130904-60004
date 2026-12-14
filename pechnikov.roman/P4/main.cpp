#include <iostream>
#include "mystring.hpp"

namespace pechnikov
{
  std::istream& getLine(std::istream& in, String& str);
  char* delspace(const char* str, char* nice_str, size_t lenght) noexcept;
  std::ostream& operator<<(std::ostream& out, const String& s);
}

int main()
{
  char* buf = nullptr;
  try
  {
    pechnikov::String str;
    pechnikov::getLine(std::cin, str);
    if (str.size() == 0)
    {
      throw std::invalid_argument("Empty string");
    }
    buf = new char[str.size() + 1];
    const pechnikov::String nice_str = pechnikov::delspace(str.data(), buf, str.size());
    delete[] buf;
    buf = nullptr;
    std::cout << nice_str << "\n";
  }
  catch (const std::exception& err)
  {
    delete[] buf;
    std::cerr << err.what() << "\n";
    return 1;
  }
}

std::istream& pechnikov::getLine(std::istream& in, String& str)
{
  while (true)
  {
    const int ch = in.get();
    if (ch == EOF || ch == '\n')
    {
      break;
    }
    str.add(str.size(), ch);
  }
  return in;
}

char* pechnikov::delspace(const char* str, char* buf, size_t length) noexcept
{
  int space_pod = 1;
  int length_nice = 0;
  for (size_t i = 0; i < length; i++)
  {
    if (str[i] == ' ')
    {
      space_pod += 1;
    }
    else
    {
      space_pod = 0;
    }
    if (space_pod <= 1)
    {
      buf[length_nice] = str[i];
      length_nice += 1;
    }
  }
  if (length_nice > 0 && buf[length_nice - 1] == ' ')
  {
    --length_nice;
  }

  buf[length_nice] = '\0';
  return buf;
}
std::ostream& pechnikov::operator<<(std::ostream& out, const pechnikov::String& s)
{
  for (size_t i = 0; i < s.size_; i++)
  {
    out << s[i];
  }
  return out;
}
