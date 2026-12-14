#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"
class Diamond: public Shape
{
public:
  Diamond(double d1, double d2, point_t p);
  double getArea() override;
  rectangle_t getFrameRect() override;
  void move(point_t target) override;
  void move(double dx, double dy) override;
  void scale(double coeff) override;
protected:
  double d1_, d2_;
  point_t center_;
};

#endif
