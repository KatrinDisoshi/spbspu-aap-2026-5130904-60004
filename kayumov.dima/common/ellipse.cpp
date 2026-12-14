#include "ellipse.hpp"
#include <stdexcept>

namespace
{
  const double PI = 3.14159265358979323846;
  const double DIAMETER_FACTOR = 2.0;
}

kayumov::Ellipse::Ellipse(double radius_x, double radius_y, const point_t& pos):
  radius_x_(radius_x),
  radius_y_(radius_y),
  pos_(pos)
{
  if ((radius_x_ <= 0.0) || (radius_y_ <= 0.0))
  {
    throw std::invalid_argument("Invalid ellipse radii");
  }
}

double kayumov::Ellipse::getArea() const
{
  return PI * radius_x_ * radius_y_;
}

kayumov::rectangle_t kayumov::Ellipse::getFrameRect() const
{
  return {DIAMETER_FACTOR * radius_x_, DIAMETER_FACTOR * radius_y_, pos_};
}

void kayumov::Ellipse::move(const point_t& pos)
{
  pos_ = pos;
}

void kayumov::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void kayumov::Ellipse::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  radius_x_ *= factor;
  radius_y_ *= factor;
}

kayumov::Shape* kayumov::Ellipse::clone() const
{
  return new Ellipse(*this);
}
