#include "ring.hpp"
#include <cmath>
#include <stdexcept>

namespace anikina
{
  Ring::Ring(const point_t & pos, double outer_radius, double inner_radius):
    pos_(pos),
    outer_radius_(outer_radius),
    inner_radius_(inner_radius)
  {
    if (inner_radius_ <= 0.0 || outer_radius_ <= inner_radius_)
    {
      throw std::invalid_argument("Ring: radii must satisfy 0 < inner < outer");
    }
  }

  double Ring::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter = 2 * outer_radius_;
    return {diameter, diameter, pos_};
  }

  void Ring::move(const point_t & new_pos)
  {
    pos_ = new_pos;
  }

  void Ring::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Ring::scale(double scale_coefficient)
  {
    if (scale_coefficient <= 0.0)
    {
      throw std::invalid_argument("Ring: scale coefficient must be positive");
    }

    outer_radius_ *= scale_coefficient;
    inner_radius_ *= scale_coefficient;
  }

  Shape * Ring::clone() const
  {
    return new Ring(*this);
  }
}
