#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"
#include "base-types.hpp"
namespace serdyukov
{
  class Rectangle: public Shape
  {
  private:
    rectangle_t rectangle_;

  public:
    Rectangle(double width, double height, const point_t& point);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;
  };

}

#endif
