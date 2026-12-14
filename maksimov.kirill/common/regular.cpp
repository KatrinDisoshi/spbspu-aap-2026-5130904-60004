#include "regular.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace maksimov
{
  const double pi = 3.14159265358979323846;
  const double minVertexCount = 3;
  const double two = 2;
}

maksimov::Regular::Regular(point_t center, double r, double n):
  center_(center),
  r_(r),
  n_(n)
{
  if (r <= 0)
  {
    throw std::invalid_argument("Radius must be positive");
  }
  if (n < minVertexCount || std::floor(n) != n)
  {
    throw std::invalid_argument("Number of vertices must be an integer not less than 3");
  }
}

maksimov::Shape *maksimov::Regular::clone() const
{
  return new Regular(*this);
}

double maksimov::Regular::getArea() const
{
  return n_ * r_ * r_ * std::sin(two * pi / n_) / two;
}

maksimov::rectangle_t maksimov::Regular::getFrameRect() const
{
  const std::size_t count = static_cast< std::size_t >(n_);
  double min_x = 0;
  double max_x = 0;
  double min_y = 0;
  double max_y = 0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double angle = two * pi * i / n_;
    const double x = center_.x + r_ * std::cos(angle);
    const double y = center_.y + r_ * std::sin(angle);
    if (i == 0 || x < min_x)
    {
      min_x = x;
    }
    if (i == 0 || x > max_x)
    {
      max_x = x;
    }
    if (i == 0 || y < min_y)
    {
      min_y = y;
    }
    if (i == 0 || y > max_y)
    {
      max_y = y;
    }
  }
  const point_t center{(min_x + max_x) / two, (min_y + max_y) / two};
  return rectangle_t{center, max_x - min_x, max_y - min_y};
}

void maksimov::Regular::move(point_t target)
{
  center_ = target;
}

void maksimov::Regular::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void maksimov::Regular::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  r_ *= k;
}
