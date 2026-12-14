#include "circle.hpp"
#include <stdexcept>

namespace
{
  const double PI = 3.14159265358979323846;
}

namespace zaytseva
{
  Circle::Circle(double r, const point_t& p):
    radius_(r),
    pos_(p)
  {
    if (r <= 0.0)
    {
      throw std::invalid_argument("Invalid radius");
    }
  }
  double Circle::getArea() const
  {
    return PI * radius_ * radius_;
  }
  rectangle_t Circle::getFrameRect() const
  {
    return {2 * radius_, 2 * radius_, pos_};
  }
  void Circle::move(const point_t& p)
  {
    pos_ = p;
  }
  void Circle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }
  void Circle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Invalid coefficient");
    }
    radius_ *= k;
  }
  Shape* Circle::clone() const
  {
    return new Circle(*this);
  }
}
