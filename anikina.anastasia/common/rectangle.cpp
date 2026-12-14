#include "rectangle.hpp"
#include <stdexcept>

namespace anikina
{
  Rectangle::Rectangle(double width, double height, const point_t & pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Rectangle: width and height must be positive");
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

  void Rectangle::move(const point_t & new_pos)
  {
    pos_ = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double scale_coefficient)
  {
    if (scale_coefficient <= 0.0)
    {
      throw std::invalid_argument("Rectangle: scale coefficient must be positive");
    }

    width_ *= scale_coefficient;
    height_ *= scale_coefficient;
  }

  Shape * Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
