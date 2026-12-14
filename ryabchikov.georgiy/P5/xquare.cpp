#include "xquare.hpp"
#include <cmath>
#include <stdexcept>

ryabchikov::Xquare::Xquare(point_t center, double side):
  center_(center),
  side_(side)
{
  if (side_ <= 0)
  {
    throw std::invalid_argument("xquare: side must be positive");
  }
}

double ryabchikov::Xquare::getArea() const
{
  return side_ * side_;
}

ryabchikov::rectangle_t ryabchikov::Xquare::getFrameRect() const
{
  const double diagonal = side_ * std::sqrt(2);
  return rectangle_t{diagonal, diagonal, center_};
}

void ryabchikov::Xquare::move(point_t point)
{
  center_ = point;
}

void ryabchikov::Xquare::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void ryabchikov::Xquare::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  side_ *= k;
}
