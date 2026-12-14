#include "rectangle.hpp"
#include <stdexcept>

fomin::Rectangle::Rectangle(const point_t& pos, double width, double height):
  pos_(pos),
  width_(width),
  height_(height)
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Width and height must be more than zero");
  }
}

double fomin::Rectangle::getArea() const
{
  return width_ * height_;
}

fomin::rectangle_t fomin::Rectangle::getFrameRectangle() const
{
  return {width_, height_, pos_};
}

void fomin::Rectangle::move(const point_t& pos)
{
  pos_ = pos;
}

void fomin::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void fomin::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("incrase factor must be more than zero ");
  }
  height_ *= factor;
  width_ *= factor;
}
