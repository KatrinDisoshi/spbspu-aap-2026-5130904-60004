#ifndef XSQUARE_HPP
#define XSQUARE_HPP

#include "../common/shape.hpp"

namespace ibragimov
{
  class Xsquare: public Shape
  {
  public:
    Xsquare(double side, point_t pos);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double side_;
    point_t pos_;
  };
}

#endif
