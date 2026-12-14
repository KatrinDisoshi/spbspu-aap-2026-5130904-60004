#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace ermolaeva
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t & center, double hor_diag, double ver_diag);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    point_t center_;
    double hor_diag_;
    double ver_diag_;
  };
}

#endif
