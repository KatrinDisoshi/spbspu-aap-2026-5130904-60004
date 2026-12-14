#include "bubble.hpp"
#include <stdexcept>

namespace
{
  const double PI = 3.14159265358979323846;
}

namespace zaytseva
{
  Bubble::Bubble(const point_t& circle_center, double radius, const point_t& pos):
    circle_center_(circle_center),
    radius_(radius),
    pos_(pos)
  {
    if (radius_ <= 0.0)
    {
      throw std::invalid_argument("Invalid radius");
    }
    const double dx = pos_.x - circle_center_.x;
    const double dy = pos_.y - circle_center_.y;
    const double dist_sq = dx * dx + dy * dy;
    if (dist_sq <= 0.0 || dist_sq >= radius_ * radius_)
    {
      throw std::invalid_argument("Center must be inside the circle and differ from its center");
    }
  }

  double Bubble::getArea() const
  {
    return PI * radius_ * radius_;
  }
  rectangle_t Bubble::getFrameRect() const
  {
    return {2 * radius_, 2 * radius_, circle_center_};
  }
  void Bubble::move(const point_t& p)
  {
    move(p.x - pos_.x, p.y - pos_.y);
  }
  void Bubble::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    circle_center_.x += dx;
    circle_center_.y += dy;
  }
  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Invalid koef");
    }
    circle_center_.x = pos_.x + (circle_center_.x - pos_.x) * k;
    circle_center_.y = pos_.y + (circle_center_.y - pos_.y) * k;
    radius_ *= k;
  }
  Shape* Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
