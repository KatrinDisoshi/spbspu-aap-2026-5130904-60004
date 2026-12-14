#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include <fstream>

namespace skiruta
{
  void runStaticVariant(std::ifstream &file, std::ofstream &out, int width, int height);
  void runDynamicVariant(std::ifstream &file, std::ofstream &out, int width, int height, int **&matrix);
}

#endif
