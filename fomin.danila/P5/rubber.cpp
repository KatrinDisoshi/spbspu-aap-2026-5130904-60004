#include "rubber.hpp"
#include <stdexcept>

static const double PI = 3.1415926;
fomin::Rubber::Rubber(const point_t& pos_bigger, double bigger_radius, const point_t& pos_lower, double lower_radius):
  pos_bigger_(pos_bigger),
  bigger_radius_(bigger_radius),
  pos_lower_(pos_lower),
  lower_radius_(lower_radius)
{
  if (bigger_radius <= 0.0 || lower_radius <= 0.0)
  {
    throw std::invalid_argument("Every raduis must be more than zero");
  }
}

double fomin::Rubber::getArea() const
{
  return PI * (bigger_radius_ * bigger_radius_ - lower_radius_ * lower_radius_);
}

fomin::rectangle_t fomin::Rubber::getFrameRectangle() const
{
  return {bigger_radius_ + bigger_radius_, bigger_radius_ + bigger_radius_, pos_bigger_};
}

void fomin::Rubber::move(const point_t& pos)
{
  const double dx = pos.x - pos_lower_.x;
  const double dy = pos.y - pos_lower_.y;
  move(dx, dy);
}

void fomin::Rubber::move(double dx, double dy)
{
  pos_bigger_.x += dx;
  pos_bigger_.y += dy;
  pos_lower_.y += dy;
  pos_lower_.x += dx;
}

void fomin::Rubber::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be more than zero");
  }
  bigger_radius_ *= factor;
  lower_radius_ *= factor;
  pos_bigger_.x = pos_lower_.x + (pos_bigger_.x - pos_lower_.x) * factor;
  pos_bigger_.y = pos_lower_.y + (pos_bigger_.y - pos_lower_.y) * factor;
}
