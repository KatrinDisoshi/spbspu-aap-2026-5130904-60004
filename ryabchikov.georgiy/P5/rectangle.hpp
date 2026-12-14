#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace ryabchikov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t lower_left, point_t upper_right);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
