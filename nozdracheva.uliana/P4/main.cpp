#include <iostream>
#include <new>
#include <cstddef>
#include <cctype>
#include <stdexcept>
#include <utility>

const int invalid_data = 1;
const int max_ascii = 127;
const std::size_t initial_size = 16;
const std::size_t growth_factor = 2;

namespace nozdracheva
{
  class AsciiString
  {
  public:
    AsciiString();
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    ~AsciiString();

    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;

    void insert(std::size_t pos, char c);
    void insert(std::size_t pos, const char* str);
    void insert(std::size_t pos, const AsciiString& str);
    void erase(std::size_t pos, std::size_t count = 1);
    void append(char c);
    void clear();

    char& operator[](std::size_t pos);
    const char& operator[](std::size_t pos) const;
    char& at(std::size_t pos);
    const char& at(std::size_t pos) const;

    char* data();
    const char* data() const;
    const char* cStr() const;
    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;

  private:
    char* str_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t new_capacity);
    void ensureCapacity(std::size_t needed);
  };

  class WordArray
  {
  public:
    WordArray();
    ~WordArray();
    WordArray(const WordArray&) = delete;
    WordArray& operator=(const WordArray&) = delete;

    void append(AsciiString&& word);
    const AsciiString& operator[](std::size_t pos) const;
    std::size_t size() const;

  private:
    AsciiString* words_;
    std::size_t count_;
  };

  bool isSpace(char c);
  bool isNewline(char c);
  std::istream& getline(std::istream& in, AsciiString& str);
  std::istream& getline(std::istream& in, AsciiString& str, bool (*is_delimiter)(char));
  std::istream& getline(std::istream& in, AsciiString& str, bool (*is_delimiter)(char), char& delimiter);
  char* removeVowels(const char* str, char* res);
}

int main()
{
  try
  {
    nozdracheva::WordArray words;
    while (true)
    {
      nozdracheva::AsciiString word;
      char delimiter = 0;
      nozdracheva::getline(std::cin, word, nozdracheva::isSpace, delimiter);

      if (!word.empty())
      {
        words.append(std::move(word));
      }

      if (std::cin.bad() || (std::cin.fail() && !std::cin.eof()))
      {
        std::cerr << "Input error\n";
        return invalid_data;
      }

      if (delimiter == '\n' || std::cin.eof())
      {
        break;
      }
    }

    for (std::size_t i = 0; i < words.size(); ++i)
    {
      char* const res = new char[words[i].size() + 1];
      nozdracheva::removeVowels(words[i].cStr(), res);
      std::cout << res << "\n";
      delete[] res;
    }

    if (words.size() == 0)
    {
      std::cerr << "Empty input\n";
      return invalid_data;
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Memory allocation error\n";
    return invalid_data;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return invalid_data;
  }

  return 0;
}

namespace nozdracheva
{
  AsciiString::AsciiString():
    str_(new char[initial_size]),
    size_(0),
    capacity_(initial_size)
  {
    str_[0] = '\0';
  }

  AsciiString::AsciiString(const AsciiString& other):
    str_(new char[other.capacity_ == 0 ? initial_size : other.capacity_]),
    size_(other.size_),
    capacity_(other.capacity_ == 0 ? initial_size : other.capacity_)
  {
    for (std::size_t i = 0; i <= size_; ++i)
    {
      str_[i] = other.cStr()[i];
    }
  }

  AsciiString::AsciiString(AsciiString&& other) noexcept:
    str_(other.str_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.str_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  AsciiString::~AsciiString()
  {
    delete[] str_;
  }

  AsciiString& AsciiString::operator=(const AsciiString& other)
  {
    if (this != &other)
    {
      AsciiString temp(other);
      std::swap(str_, temp.str_);
      std::swap(size_, temp.size_);
      std::swap(capacity_, temp.capacity_);
    }
    return *this;
  }

  AsciiString& AsciiString::operator=(AsciiString&& other) noexcept
  {
    if (this != &other)
    {
      delete[] str_;
      str_ = other.str_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.str_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void AsciiString::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }

    char* const temp = new char[new_capacity];
    for (std::size_t i = 0; i <= size_; ++i)
    {
      temp[i] = cStr()[i];
    }

    delete[] str_;
    str_ = temp;
    capacity_ = new_capacity;
  }

  void AsciiString::ensureCapacity(std::size_t needed)
  {
    if (needed <= capacity_)
    {
      return;
    }

    std::size_t new_capacity = capacity_ == 0 ? initial_size : capacity_;
    while (new_capacity < needed)
    {
      if (new_capacity > static_cast< std::size_t >(-1) / growth_factor)
      {
        throw std::length_error("String is too long");
      }
      new_capacity *= growth_factor;
    }
    reserve(new_capacity);
  }

  void AsciiString::insert(std::size_t pos, char c)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Invalid index");
    }

    if (c == '\0' || static_cast< unsigned char >(c) > max_ascii)
    {
      throw std::invalid_argument("Invalid ASCII character");
    }

    if (size_ >= static_cast< std::size_t >(-1) - 1)
    {
      throw std::length_error("String is too long");
    }

    ensureCapacity(size_ + 2);

    for (std::size_t i = size_ + 1; i > pos; --i)
    {
      str_[i] = str_[i - 1];
    }
    str_[pos] = c;
    ++size_;
  }

  void AsciiString::insert(std::size_t pos, const char* str)
  {
    if (!str)
    {
      throw std::invalid_argument("Invalid string");
    }

    AsciiString temp;
    for (std::size_t i = 0; str[i] != '\0'; ++i)
    {
      temp.append(str[i]);
    }
    insert(pos, temp);
  }

  void AsciiString::insert(std::size_t pos, const AsciiString& str)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Invalid index");
    }

    if (this == &str)
    {
      const AsciiString temp(str);
      insert(pos, temp);
      return;
    }

    if (str.empty())
    {
      return;
    }

    if (str.size_ >= static_cast< std::size_t >(-1) - size_)
    {
      throw std::length_error("String is too long");
    }

    ensureCapacity(size_ + str.size_ + 1);

    for (std::size_t i = size_ + 1; i > pos; --i)
    {
      str_[i + str.size_ - 1] = str_[i - 1];
    }
    for (std::size_t i = 0; i < str.size_; ++i)
    {
      str_[pos + i] = str[i];
    }
    size_ += str.size_;
  }

  void AsciiString::erase(std::size_t pos, std::size_t count)
  {
    if (pos > size_ || count > size_ - pos)
    {
      throw std::out_of_range("Invalid index");
    }

    if (count == 0)
    {
      return;
    }

    for (std::size_t i = pos; i + count <= size_; ++i)
    {
      str_[i] = str_[i + count];
    }
    size_ -= count;
  }

  void AsciiString::append(char c)
  {
    insert(size_, c);
  }

  void AsciiString::clear()
  {
    size_ = 0;
    if (str_)
    {
      str_[0] = '\0';
    }
  }

  char& AsciiString::operator[](std::size_t pos)
  {
    return str_[pos];
  }

  const char& AsciiString::operator[](std::size_t pos) const
  {
    return str_[pos];
  }

  char& AsciiString::at(std::size_t pos)
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Invalid index");
    }
    return str_[pos];
  }

  const char& AsciiString::at(std::size_t pos) const
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Invalid index");
    }
    return str_[pos];
  }

  char* AsciiString::data()
  {
    return str_;
  }

  const char* AsciiString::data() const
  {
    return cStr();
  }

  const char* AsciiString::cStr() const
  {
    return str_ ? str_ : "";
  }

  std::size_t AsciiString::size() const
  {
    return size_;
  }

  std::size_t AsciiString::capacity() const
  {
    return capacity_;
  }

  bool AsciiString::empty() const
  {
    return size_ == 0;
  }

  WordArray::WordArray():
    words_(nullptr),
    count_(0)
  {}

  WordArray::~WordArray()
  {
    delete[] words_;
  }

  void WordArray::append(AsciiString&& word)
  {
    if (count_ >= static_cast< std::size_t >(-1) / sizeof(AsciiString))
    {
      throw std::length_error("Too many words");
    }

    AsciiString* const temp = new AsciiString[count_ + 1];
    for (std::size_t i = 0; i < count_; ++i)
    {
      temp[i] = std::move(words_[i]);
    }
    temp[count_] = std::move(word);
    delete[] words_;
    words_ = temp;
    ++count_;
  }

  const AsciiString& WordArray::operator[](std::size_t pos) const
  {
    return words_[pos];
  }

  std::size_t WordArray::size() const
  {
    return count_;
  }

  bool isSpace(char c)
  {
    return std::isspace(static_cast< unsigned char >(c)) != 0;
  }

  bool isNewline(char c)
  {
    return c == '\n';
  }

  std::istream& getline(std::istream& in, AsciiString& str)
  {
    char delimiter = 0;
    return getline(in, str, isNewline, delimiter);
  }

  std::istream& getline(std::istream& in, AsciiString& str, bool (*is_delimiter)(char))
  {
    char delimiter = 0;
    return getline(in, str, is_delimiter, delimiter);
  }

  std::istream& getline(std::istream& in, AsciiString& str, bool (*is_delimiter)(char), char& delimiter)
  {
    if (!is_delimiter)
    {
      throw std::invalid_argument("Invalid delimiter");
    }

    str.clear();
    delimiter = 0;
    char c = 0;

    while (in.get(c))
    {
      if (is_delimiter(c))
      {
        delimiter = c;
        break;
      }
      str.append(c);
    }

    return in;
  }

  char* removeVowels(const char* str, char* res)
  {
    std::size_t j = 0;

    for (std::size_t i = 0; str[i] != '\0'; ++i)
    {
      const char c = static_cast< char >(std::tolower(static_cast< unsigned char >(str[i])));

      if (c != 'a' && c != 'e' && c != 'i' && c != 'o' && c != 'u')
      {
        res[j] = str[i];
        ++j;
      }
    }

    res[j] = '\0';
    return res;
  }
}
