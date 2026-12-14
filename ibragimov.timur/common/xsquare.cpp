#include "../common/xsquare.hpp"

#include <cmath>
#include <stdexcept>

namespace ibragimov
{
  Xsquare::Xsquare(double side, point_t pos):
    side_(side),
    pos_(pos)
  {}

  Shape *Xsquare::clone() const
  {
    return new Xsquare(*this);
  }

  double Xsquare::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Xsquare::getFrameRect() const
  {
    const double koef = 2.0;
    const double frame_side = side_ * std::sqrt(koef);
    return {frame_side, frame_side, pos_};
  }

  void Xsquare::move(point_t pos)
  {
    pos_ = pos;
  }

  void Xsquare::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Xsquare::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("K must be > 0");
    }
    side_ *= k;
  }
}
