#include <iostream>
#include "LocalMaxCounter.hpp"

int main()
{
  std::cout << "Type sequence of ints, 0 - end of input\n";

  romanov::ISeqProperty* const prop = new romanov::LocalMaxCounter();
  int value = 0;

  try
  {
    while (std::cin >> value && value != 0)
    {
      (*prop)(value);
    }

    if (std::cin.fail())
    {
      std::cerr << "Integers only\n";
      delete prop;
      return 1;
    }

    const size_t result = (*prop)();
    std::cout << result << "\n";
  }
  catch (const std::logic_error& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    delete prop;
    return 2;
  }

  delete prop;
  return 0;
}
