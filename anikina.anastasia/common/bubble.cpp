#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace anikina
{
  Bubble::Bubble(const point_t & circle_center, double radius, const point_t & pos):
    circle_center_(circle_center),
    radius_(radius),
    pos_(pos)
  {
    if (radius_ <= 0.0)
    {
      throw std::invalid_argument("Bubble: radius must be positive");
    }

    const double dx = pos_.x - circle_center_.x;
    const double dy = pos_.y - circle_center_.y;
    const double distance_squared = dx * dx + dy * dy;

    if (distance_squared <= 0.0 || distance_squared >= radius_ * radius_)
    {
      throw std::invalid_argument("Bubble: center must be inside the circle and differ from its center");
    }
  }

  double Bubble::getArea() const
  {
    const double pi = std::acos(-1.0);
    return pi * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    const double diameter = 2 * radius_;
    return {diameter, diameter, circle_center_};
  }

  void Bubble::move(const point_t & new_pos)
  {
    move(new_pos.x - pos_.x, new_pos.y - pos_.y);
  }

  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    circle_center_.x += dx;
    circle_center_.y += dy;
  }

  void Bubble::scale(double scale_coefficient)
  {
    if (scale_coefficient <= 0.0)
    {
      throw std::invalid_argument("Bubble: scale coefficient must be positive");
    }

    circle_center_.x = pos_.x + (circle_center_.x - pos_.x) * scale_coefficient;
    circle_center_.y = pos_.y + (circle_center_.y - pos_.y) * scale_coefficient;
    radius_ *= scale_coefficient;
  }

  Shape * Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
