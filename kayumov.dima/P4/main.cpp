#include "ascii-string.hpp"
#include "string-io.hpp"
#include "uni-two.hpp"
#include <cstring>
#include <iostream>
#include <new>

int main()
{
  const char* const literal_str = "def_";
  char* result_buffer = nullptr;

  try
  {
    kayumov::AsciiString input_str;
    kayumov::getline(std::cin, input_str);

    if (input_str.empty())
    {
      std::cerr << "Error: Input is empty.\n";
      return 1;
    }

    const size_t result_capacity = input_str.size() + std::strlen(literal_str) + 1;
    result_buffer = new char[result_capacity];

    char* const status = kayumov::mergeInterleaved(result_buffer, input_str.cStr(), literal_str, result_capacity);

    if (status != nullptr)
    {
      std::cout << result_buffer << "\n";
    }
    else
    {
      std::cerr << "Error: Transformation failed due to invalid arguments.\n";
      delete[] result_buffer;
      return 1;
    }

    delete[] result_buffer;
  }
  catch (const std::bad_alloc& e)
  {
    std::cerr << "Error: Memory allocation failed (" << e.what() << ").\n";
    delete[] result_buffer;
    return 1;
  }

  return 0;
}
