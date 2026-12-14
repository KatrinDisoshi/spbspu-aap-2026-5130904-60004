#include "moninc-counter.hpp"
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>

int main()
{
  try {
    std::unique_ptr< dorofeev::ISeqProperty > counter(new dorofeev::MonIncCounter());
    int x = 0;
    while (std::cin >> x) {
      if (x == 0) {
        std::cout << (*counter)() << '\n';
        return 0;
      }
      (*counter)(x);
    }
    throw std::invalid_argument("input is not a valid sequence");
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
