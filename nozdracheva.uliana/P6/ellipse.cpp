#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

namespace nozdracheva
{
  Ellipse::Ellipse(double radius_x, double radius_y, const point_t& pos):
    radius_x_(radius_x),
    radius_y_(radius_y),
    pos_(pos)
  {
    if (!std::isfinite(radius_x_) || !std::isfinite(radius_y_) || !std::isfinite(pos_.x) || !std::isfinite(pos_.y)
        || radius_x_ <= 0 || radius_y_ <= 0)
    {
      throw std::invalid_argument("Invalid ellipse");
    }
  }

  double Ellipse::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2 * radius_x_, 2 * radius_y_, pos_};
  }

  void Ellipse::move(const point_t& point)
  {
    pos_ = point;
  }

  void Ellipse::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ellipse::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Invalid scale");
    }
    radius_x_ *= k;
    radius_y_ *= k;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
