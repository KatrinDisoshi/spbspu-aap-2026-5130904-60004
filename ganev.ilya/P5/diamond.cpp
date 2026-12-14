#include "diamond.hpp"

Diamond::Diamond(double d1, double d2, point_t p):
  d1_(d1),
  d2_(d2),
  center_(p)
{}

double Diamond::getArea()
{
  const double half = 2.0;
  return (d1_ * d2_) / half;
}

rectangle_t Diamond::getFrameRect()
{
  return {d1_, d2_, center_};
}

void Diamond::move(point_t target)
{
  center_ = target;
}

void Diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Diamond::scale(double coeff)
{
  d1_ *= coeff;
  d2_ *= coeff;
}

