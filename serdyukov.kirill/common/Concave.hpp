#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace serdyukov
{
  class Concave: public Shape
  {
  private:
    point_t center_;

    double r1_;
    double r2_;
    double r3_;
    double angle1_;
    double angle2_;
    double angle3_;

  public:
    Concave(const point_t& center, double r1, double r2, double r3, double angle1, double angle2, double angle3);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;
  };
}

#endif
