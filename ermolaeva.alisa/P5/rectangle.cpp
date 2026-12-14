#include "rectangle.hpp"
#include <stdexcept>

namespace ermolaeva
{
  Rectangle::Rectangle(const point_t & pos, double width, double height):
    pos_(pos),
    width_(width),
    height_(height)
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("rectangle sides must be positive");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t & p)
  {
    pos_ = p;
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
      throw std::invalid_argument("scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }
}
