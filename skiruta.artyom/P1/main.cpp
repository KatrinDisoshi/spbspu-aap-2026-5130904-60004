#include <iostream>
#include <stdexcept>

#include "DivRem.hpp"

int main()
{
  try
  {
    skiruta::DivRem seq;
    int n = 0;
    while (true)
    {
      if (!(std::cin >> n))
      {
        throw std::invalid_argument("wrong input");
      }
      if (n == 0)
      {
        break;
      }
      seq(n);
    }
    std::cout << "Result: " << seq() << std::endl;
    return 0;
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }
  catch (const std::runtime_error& e)
  {
    std::cerr << "Error: " << e.what() << std::endl;
    return 2;
  }
}
