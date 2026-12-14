#ifndef RING_HPP
#define RING_HPP
#include "shape.hpp"
namespace fomin
{
  class Ring: public Shape
  {
  public:
    Ring(const point_t& pos, double bigger_range, double lower_range);
    double getArea() const override;
    rectangle_t getFrameRectangle() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double bigger_range_;
    double lower_range_;
  };
}
#endif
