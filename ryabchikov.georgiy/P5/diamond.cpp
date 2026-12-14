#include "diamond.hpp"
#include <stdexcept>

ryabchikov::Diamond::Diamond(point_t center, double horizontal, double vertical):
  center_(center),
  horizontal_(horizontal),
  vertical_(vertical)
{
  if (horizontal_ <= 0 || vertical_ <= 0)
  {
    throw std::invalid_argument("diamond: diagonals must be positive");
  }
}

double ryabchikov::Diamond::getArea() const
{
  return horizontal_ * vertical_ / 2;
}

ryabchikov::rectangle_t ryabchikov::Diamond::getFrameRect() const
{
  return rectangle_t{horizontal_, vertical_, center_};
}

void ryabchikov::Diamond::move(point_t point)
{
  center_ = point;
}

void ryabchikov::Diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void ryabchikov::Diamond::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  horizontal_ *= k;
  vertical_ *= k;
}
