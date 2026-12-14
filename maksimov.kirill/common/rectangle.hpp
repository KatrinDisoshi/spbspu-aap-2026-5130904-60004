#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "shape.hpp"

namespace maksimov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t center, double width, double height);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t target) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double w_;
    double h_;
  };
}

#endif
