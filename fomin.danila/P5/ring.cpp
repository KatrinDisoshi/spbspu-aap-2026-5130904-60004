#include "ring.hpp"
#include <stdexcept>
static const double PI = 3.1415926;
fomin::Ring::Ring(const point_t& pos, double bigger_range, double lower_range):
  pos_(pos),
  bigger_range_(bigger_range),
  lower_range_(lower_range)
{
  if (bigger_range <= 0.0 || lower_range <= 0.0)
  {
    throw std::invalid_argument("every radius must be more than zero");
  }
}

double fomin::Ring::getArea() const
{
  return PI * (bigger_range_ * bigger_range_ - lower_range_ * lower_range_);
}

fomin::rectangle_t fomin::Ring::getFrameRectangle() const
{
  return {bigger_range_ + bigger_range_, bigger_range_ + bigger_range_, pos_};
}

void fomin::Ring::move(const point_t& pos)
{
  pos_ = pos;
}

void fomin::Ring::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void fomin::Ring::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("inraise factor must be more than zero");
  }
  bigger_range_ *= factor;
  lower_range_ *= factor;
}
