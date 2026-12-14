#include "read-words.hpp"
#include <utility>

namespace dorofeev {
  String *readWords(std::istream &in, IsDelimiter is_delim, std::size_t &count)
  {
    count = 0;
    constexpr std::size_t initial_capacity = 16;
    std::size_t capacity = initial_capacity;
    String *words = new String[capacity];
    String current_word;

    while (readWord(in, current_word, is_delim)) {
      if (count >= capacity) {
        const std::size_t new_capacity = capacity * 2;
        String *const new_words = new String[new_capacity];
        for (std::size_t i = 0; i < count; ++i) {
          new_words[i] = std::move(words[i]);
        }
        delete[] words;
        words = new_words;
        capacity = new_capacity;
      }
      words[count] = std::move(current_word);
      ++count;
    }
    return words;
  }
}
