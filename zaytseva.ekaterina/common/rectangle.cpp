#include "rectangle.hpp"
#include <stdexcept>

namespace zaytseva
{
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    rect_{width, height, pos}
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Rectangle: invalid dimensions");
    }
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }
  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }
  void Rectangle::move(const point_t& p)
  {
    rect_.pos = p;
  }
  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }
  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Rectangle: invalid koef");
    }
    rect_.width *= k;
    rect_.height *= k;
  }
  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
