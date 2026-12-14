#include "../common/rectangle.hpp"

#include <stdexcept>

namespace ibragimov
{
  Rectangle::Rectangle(double width, double height, point_t pos):
    width_(width),
    height_(height),
    pos_(pos)
  {}

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(point_t pos)
  {
    pos_ = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("K must be > 0");
    }
    width_ *= k;
    height_ *= k;
  }
}
