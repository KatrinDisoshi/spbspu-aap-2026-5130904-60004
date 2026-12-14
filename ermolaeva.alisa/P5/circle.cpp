#include "circle.hpp"
#include <cmath>
#include <stdexcept>

namespace ermolaeva
{
  Circle::Circle(const point_t & center, double radius):
    center_(center),
    radius_(radius)
  {
    if (radius <= 0.0)
    {
      throw std::invalid_argument("radius must be positive");
    }
  }

  double Circle::getArea() const
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return {2 * radius_, 2 * radius_, center_};
  }

  void Circle::move(const point_t & p)
  {
    center_ = p;
  }

  void Circle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    radius_ *= k;
  }
}
