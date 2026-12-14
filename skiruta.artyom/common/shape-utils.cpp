#include "shape-utils.hpp"

#include <algorithm>
#include <stdexcept>

namespace skiruta
{
  constexpr double HALF_DIVISOR = 2.0;
  constexpr std::size_t FIRST_INDEX = 1;

  double getTotalArea(const Shape *const *const shapes, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t getTotalFrameRect(const Shape *const *const shapes, std::size_t count)
  {
    if (count == 0)
    {
      return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
    }

    const rectangle_t first_frame = shapes[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / HALF_DIVISOR;
    double max_x = first_frame.pos.x + first_frame.width / HALF_DIVISOR;
    double min_y = first_frame.pos.y - first_frame.height / HALF_DIVISOR;
    double max_y = first_frame.pos.y + first_frame.height / HALF_DIVISOR;

    for (std::size_t i = FIRST_INDEX; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / HALF_DIVISOR);
      max_x = std::max(max_x, frame.pos.x + frame.width / HALF_DIVISOR);
      min_y = std::min(min_y, frame.pos.y - frame.height / HALF_DIVISOR);
      max_y = std::max(max_y, frame.pos.y + frame.height / HALF_DIVISOR);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    return rectangle_t{width, height, point_t{min_x + width / HALF_DIVISOR, min_y + height / HALF_DIVISOR}};
  }

  void scaleFromPoint(Shape &shape, const point_t &center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("factor must be positive");
    }

    const rectangle_t frame = shape.getFrameRect();
    const double dx = frame.pos.x - center.x;
    const double dy = frame.pos.y - center.y;

    shape.move(center);
    shape.scale(factor);
    shape.move(dx * factor, dy * factor);
  }

  void scaleAll(Shape *const *const shapes, std::size_t count, const point_t &center, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], center, factor);
    }
  }
}
