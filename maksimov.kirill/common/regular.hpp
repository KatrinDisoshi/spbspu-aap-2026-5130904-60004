#ifndef REGULAR_HPP
#define REGULAR_HPP
#include "shape.hpp"

namespace maksimov
{
  class Regular: public Shape
  {
  public:
    Regular(point_t center, double r, double n);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t target) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double r_;
    double n_;
  };
}

#endif
