#include <iostream>
#include "innum.hpp"
#include "pth-trp-property.hpp"

int main()
{
  trushin::ISeqProperty* prop = nullptr;
  try
  {
    prop = new trushin::PthTrpProperty();
    int c = trushin::inNum();
    while (c != 0)
    {
      (*prop)(c);
      c = trushin::inNum();
    }
    std::cout << (*prop)() << '\n';
    delete prop;
  }
  catch (const std::exception& e)
  {
    delete prop;
    std::cerr << e.what() << '\n';
    return 1;
  }
}
