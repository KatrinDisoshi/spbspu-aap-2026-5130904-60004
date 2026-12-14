#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "shape.hpp"
namespace romanov
{
  class Rectangle: public Shape
  {
  private:
    double width_, height_;
    point_t pos_;
  public:
    Rectangle(point_t a, point_t b, point_t c, point_t d);
    Rectangle(double width, double height, const point_t& pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t& new_center) override;
    void scale(double k) override;
    Shape* clone() const override;
  };

}
#endif
