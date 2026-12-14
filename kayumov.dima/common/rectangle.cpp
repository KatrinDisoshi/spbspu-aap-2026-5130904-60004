#include "rectangle.hpp"
#include <stdexcept>

namespace
{
  const double HALF = 2.0;
}

kayumov::Rectangle::Rectangle(double width, double height, const point_t& pos):
  rect_{width, height, pos}
{
  if ((width <= 0.0) || (height <= 0.0))
  {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

kayumov::Rectangle::Rectangle(const point_t& bottom_left, const point_t& top_right):
  rect_{top_right.x - bottom_left.x, top_right.y - bottom_left.y, {0.0, 0.0}}
{
  if ((rect_.width <= 0.0) || (rect_.height <= 0.0))
  {
    throw std::invalid_argument("Invalid rectangle corners");
  }
  rect_.pos.x = bottom_left.x + (rect_.width / HALF);
  rect_.pos.y = bottom_left.y + (rect_.height / HALF);
}

double kayumov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

kayumov::rectangle_t kayumov::Rectangle::getFrameRect() const
{
  return rect_;
}

void kayumov::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
}

void kayumov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void kayumov::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}

kayumov::Shape* kayumov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
