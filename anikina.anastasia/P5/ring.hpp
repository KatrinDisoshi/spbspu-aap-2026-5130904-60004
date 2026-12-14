#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace anikina
{
  class Ring: public Shape
  {
  private:
    point_t pos_;
    double outer_radius_;
    double inner_radius_;

  public:
    Ring(const point_t & pos, double outer_radius, double inner_radius);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & new_pos) override;
    void move(double dx, double dy) override;
    void scale(double scale_coefficient) override;
    Shape * clone() const override;
  };
}

#endif
