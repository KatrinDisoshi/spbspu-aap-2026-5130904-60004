#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "../common/base-types.hpp"

namespace ibragimov
{
  class Shape
  {
  public:
    virtual Shape *clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(point_t pos) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double k) = 0;
    virtual ~Shape() = default;
  };
}

#endif
