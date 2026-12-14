#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

class Rectangle: public Shape
{
public:
  Rectangle(double w, double h, point_t p);
  double getArea() override;
  rectangle_t getFrameRect() override;
  void move(point_t target) override;
  void move(double dx, double dy) override;
  void scale(double coeff) override;
private:
  rectangle_t rect_;
};

#endif
