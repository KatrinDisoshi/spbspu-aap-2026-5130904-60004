#include "rectangle.hpp"
#include <stdexcept>

maksimov::Rectangle::Rectangle(point_t center, double width, double height):
  center_(center),
  w_(width),
  h_(height)
{
  if (width <= 0 || height <= 0)
  {
    throw std::invalid_argument("Rectangle sides must be positive");
  }
}

maksimov::Shape *maksimov::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double maksimov::Rectangle::getArea() const
{
  return w_ * h_;
}

maksimov::rectangle_t maksimov::Rectangle::getFrameRect() const
{
  return rectangle_t{center_, w_, h_};
}

void maksimov::Rectangle::move(point_t target)
{
  center_ = target;
}

void maksimov::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void maksimov::Rectangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  w_ *= k;
  h_ *= k;
}
