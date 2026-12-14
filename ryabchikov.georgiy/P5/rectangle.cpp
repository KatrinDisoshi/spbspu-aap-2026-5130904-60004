#include "rectangle.hpp"
#include <stdexcept>

ryabchikov::Rectangle::Rectangle(point_t lower_left, point_t upper_right):
  center_{(lower_left.x + upper_right.x) / 2, (lower_left.y + upper_right.y) / 2},
  width_(upper_right.x - lower_left.x),
  height_(upper_right.y - lower_left.y)
{
  if (width_ <= 0 || height_ <= 0)
  {
    throw std::invalid_argument("rectangle: wrong corners");
  }
}

double ryabchikov::Rectangle::getArea() const
{
  return width_ * height_;
}

ryabchikov::rectangle_t ryabchikov::Rectangle::getFrameRect() const
{
  return rectangle_t{width_, height_, center_};
}

void ryabchikov::Rectangle::move(point_t point)
{
  center_ = point;
}

void ryabchikov::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void ryabchikov::Rectangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  width_ *= k;
  height_ *= k;
}
