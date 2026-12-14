#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

namespace nozdracheva
{
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (!std::isfinite(width_) || !std::isfinite(height_) || !std::isfinite(pos_.x) || !std::isfinite(pos_.y)
        || width_ <= 0 || height_ <= 0)
    {
      throw std::invalid_argument("Invalid rectangle");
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

  void Rectangle::move(const point_t& point)
  {
    pos_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Invalid scale");
    }
    width_ *= k;
    height_ *= k;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
