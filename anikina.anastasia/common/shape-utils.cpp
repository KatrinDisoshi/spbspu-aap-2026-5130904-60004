#include "shape-utils.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace anikina
{
  void scaleRelativeTo(Shape & shape, const point_t & scale_point, double scale_coefficient)
  {
    if (!(scale_coefficient > 0.0))
    {
      throw std::invalid_argument("scale coefficient must be positive");
    }

    const point_t center_before = shape.getFrameRect().pos;
    shape.move(scale_point);
    const point_t center_after = shape.getFrameRect().pos;
    const double dx = center_before.x - center_after.x;
    const double dy = center_before.y - center_after.y;
    shape.scale(scale_coefficient);
    shape.move(dx * scale_coefficient, dy * scale_coefficient);
  }

  rectangle_t unionFrame(const rectangle_t & first, const rectangle_t & second)
  {
    const double left = std::min(first.pos.x - first.width / 2, second.pos.x - second.width / 2);
    const double right = std::max(first.pos.x + first.width / 2, second.pos.x + second.width / 2);
    const double bottom = std::min(first.pos.y - first.height / 2, second.pos.y - second.height / 2);
    const double top = std::max(first.pos.y + first.height / 2, second.pos.y + second.height / 2);
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printFrameInfo(const rectangle_t & frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height;
  }

  void printShapeInfo(std::size_t number, const Shape & shape)
  {
    std::cout << "Shape " << number << ": area " << shape.getArea() << "; frame: ";
    printFrameInfo(shape.getFrameRect());
    std::cout << "\n";
  }
}
