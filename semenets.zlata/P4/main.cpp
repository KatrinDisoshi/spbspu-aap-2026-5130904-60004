#include <iostream>
#include <cstring>
#include <new>
#include <stdexcept>
#include "string.hpp"
#include "getline.hpp"
#include "uncsym.hpp"

int main()
{
  try {
    const semenets::String literal("abc_ef");
    semenets::String str;
    if (!semenets::getLine(std::cin, str)) {
      std::cerr << "Error: no input\n";
      return 1;
    }
    const semenets::String result = semenets::uncSym(str, literal);
    std::cout << result.data() << "\n";
  } catch (const std::bad_alloc& e) {
    std::cerr << "Error: insufficient memory\n";
    return 1;
  }
  return 0;
}
