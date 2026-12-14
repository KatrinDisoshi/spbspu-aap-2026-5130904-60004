#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>

#include "base-types.hpp"
#include "shape.hpp"

namespace anikina
{
  void scaleRelativeTo(Shape &shape, const point_t &scale_point, double scale_coefficient);
  rectangle_t unionFrame(const rectangle_t &first, const rectangle_t &second);
  void printFrameInfo(const rectangle_t &frame);
  void printShapeInfo(std::size_t number, const Shape &shape);
}

#endif
