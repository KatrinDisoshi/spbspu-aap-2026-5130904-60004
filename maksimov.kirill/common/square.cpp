#include "square.hpp"
#include <stdexcept>

maksimov::Square::Square(point_t center, double a):
  center_(center),
  a_(a)
{
  if (a <= 0)
  {
    throw std::invalid_argument("Square side must be positive");
  }
}

maksimov::Shape *maksimov::Square::clone() const
{
  return new Square(*this);
}

double maksimov::Square::getArea() const
{
  return a_ * a_;
}

maksimov::rectangle_t maksimov::Square::getFrameRect() const
{
  return rectangle_t{center_, a_, a_};
}

void maksimov::Square::move(point_t target)
{
  center_ = target;
}

void maksimov::Square::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void maksimov::Square::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  a_ *= k;
}
