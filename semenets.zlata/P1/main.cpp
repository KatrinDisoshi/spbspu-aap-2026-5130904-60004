#include <iostream>
#include <stdexcept>
#include "count-sign-changes.hpp"

int main()
{
  try {
    semenets::CountSignChanges c;
    semenets::ISeqProperty& counter = c;

    while (true) {
      int value = 0;
      if (!(std::cin >> value)) {
        throw std::invalid_argument("Not a number enter");
      }
      if (value == 0) {
        break;
      }
      counter(value);
    }
    std::cout << counter() << "\n";
    return 0;
  } catch (const std::invalid_argument& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
