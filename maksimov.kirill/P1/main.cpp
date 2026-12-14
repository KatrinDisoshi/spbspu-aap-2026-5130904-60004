#include <iostream>
#include <stdexcept>
#include "sum-dup-property.hpp"

int main()
{
  try
  {
    maksimov::SumDupProperty property;
    while (true)
    {
      int num = 0;
      if (!(std::cin >> num))
      {
        std::cerr << "Error: invalid input format\n";
        return 1;
      }
      if (num == 0)
      {
        break;
      }
      property(num);
    }
    std::cout << property() << "\n";
  }
  catch (const std::length_error& e)
  {
    std::cerr << e.what() << "\n";
    return 2;
  }
  return 0;
}
