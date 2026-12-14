#include "Rectangle.hpp"
#include "base-types.hpp"
#include <stdexcept>
#include <limits>

namespace serdyukov
{

  Rectangle::Rectangle(double width, double height, const point_t& point):
    rectangle_(width, height, point)
  {
    if (width <= 0.0 || height <= 0)
    {
      throw std::invalid_argument("Invalid parameters for constructing rectangle");
    }
  }
  double Rectangle::getArea() const
  {
    return rectangle_.width * rectangle_.height;
  }
  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_;
  }
  void Rectangle::move(const point_t& point)
  {
    rectangle_.pos = point;
  }
  void Rectangle::move(double dx, double dy)
  {
    rectangle_.pos.x += dx;
    rectangle_.pos.y += dy;
  }
  void Rectangle::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("rectangle can't be negative or zero sides");
    }
    if (std::numeric_limits< double >::max() / coefficient < (std::max(rectangle_.height, rectangle_.width)))
    {
      throw std::invalid_argument("double type oveflow");
    }
    rectangle_.width *= coefficient;
    rectangle_.height *= coefficient;
  }
  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

}
