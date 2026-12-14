#ifndef FUNCTIONS_HPP
#define FUNCTIONS_HPP

#include "../common/base-types.hpp"
#include "composite-shape.hpp"

namespace anikina
{
  void scaleAll(CompositeShape &shapes, const point_t &scale_point, double scale_coefficient);

  rectangle_t getTotalFrame(const CompositeShape &shapes);

  void printInfo(const CompositeShape &shapes);

  void demonstrateSpecialMethods(const CompositeShape &original);
  void demonstrateRemoval(const CompositeShape &original);
}

#endif
