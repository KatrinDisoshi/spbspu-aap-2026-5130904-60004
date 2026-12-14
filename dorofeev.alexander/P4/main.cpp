#include "read-words.hpp"
#include "rep-sym.hpp"
#include <iostream>
#include <memory>

int main()
{
  std::size_t word_count = 0;

  dorofeev::String *const words = dorofeev::readWords(std::cin, &dorofeev::isSpaceDelimiter, word_count);

  if (word_count == 0) {
    std::cerr << "Error: empty input\n";
    delete[] words;
    return 1;
  }

  for (std::size_t i = 0; i < word_count; ++i) {
    const char *const src = words[i].cStr();
    const std::size_t len = words[i].size();

    char *const result = new (std::nothrow) char[len + 1];
    if (!result) {
      std::cerr << "Error: not enough memory\n";
      delete[] words;
      return 1;
    }

    dorofeev::repSym(result, src);
    std::cout << result << "\n";
    delete[] result;
  }
  delete[] words;
  return 0;
}
