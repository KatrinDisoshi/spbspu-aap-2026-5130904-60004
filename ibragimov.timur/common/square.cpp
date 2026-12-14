#include "../common/square.hpp"

#include <stdexcept>

namespace ibragimov
{
  Square::Square(double side, point_t pos):
    side_(side),
    pos_(pos)
  {}

  double Square::getArea() const
  {
    return side_ * side_;
  }

  Shape *Square::clone() const
  {
    return new Square(*this);
  }

  rectangle_t Square::getFrameRect() const
  {
    return {side_, side_, pos_};
  }

  void Square::move(point_t pos)
  {
    pos_ = pos;
  }

  void Square::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Square::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("K must be > 0");
    }
    side_ *= k;
  }
}
