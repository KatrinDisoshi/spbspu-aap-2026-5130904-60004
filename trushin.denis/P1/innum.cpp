#include "innum.hpp"
#include <stdexcept>
#include <iostream>
namespace trushin
{
  int inNum()
  {
    int num = 0;
    std::cin >> num;
    if (std::cin.fail())
    {
      throw std::logic_error("bad input");
    }
    return num;
  }
}
