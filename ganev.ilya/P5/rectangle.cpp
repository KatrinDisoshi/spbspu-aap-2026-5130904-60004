#include "rectangle.hpp"

Rectangle::Rectangle(double w, double h, point_t p):
  Shape(),
  rect_{w, h, p}
{}

double Rectangle::getArea()
{
  return rect_.width * rect_.height;
}

rectangle_t Rectangle::getFrameRect()
{
  return rect_;
}

void Rectangle::move(point_t target)
{
  rect_.pos.x = target.x;
  rect_.pos.y = target.y;
}

void Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void Rectangle::scale(double coeff)
{
  rect_.width *= coeff;
  rect_.height *= coeff;
}
