#include "uncsym.hpp"
#include "string.hpp"
namespace semenets {
  String uncSym(const String& str, String literal)
  {
    size_t len_lit = literal.size();
    literal.add(literal.size(), str.data());
    size_t i = 0;
    while (i < len_lit) {
      bool flag = false;
      for (size_t j = len_lit; j < literal.size();) {
        if (literal.data()[i] == literal.data()[j]) {
          flag = true;
          literal.del(j, j + 1);
        } else {
          j++;
        }
      }
      if (flag) {
        literal.del(i, i + 1);
        --len_lit;
      } else {
        ++i;
      }
    }
    return literal;
  }
}
