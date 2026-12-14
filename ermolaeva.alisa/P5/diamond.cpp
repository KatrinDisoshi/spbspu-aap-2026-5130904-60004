#include "diamond.hpp"
#include <stdexcept>

namespace ermolaeva
{
  Diamond::Diamond(const point_t & center, double hor_diag, double ver_diag):
    center_(center),
    hor_diag_(hor_diag),
    ver_diag_(ver_diag)
  {
    if (hor_diag <= 0.0 || ver_diag <= 0.0)
    {
      throw std::invalid_argument("diagonals must be positive");
    }
  }

  double Diamond::getArea() const
  {
    return hor_diag_ * ver_diag_ / 2;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {hor_diag_, ver_diag_, center_};
  }

  void Diamond::move(const point_t & p)
  {
    center_ = p;
  }

  void Diamond::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Diamond::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    hor_diag_ *= k;
    ver_diag_ *= k;
  }
}
