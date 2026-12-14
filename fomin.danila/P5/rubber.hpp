#ifndef RUBBER_HPP
#define RUBBER_HPP
#include "shape.hpp"
namespace fomin
{
  class Rubber: public Shape
  {
  public:
    Rubber(const point_t& pos_bigger, double bigger_raduis, const point_t& pos_lower, double lower_radius);

    double getArea() const override;
    rectangle_t getFrameRectangle() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_bigger_;
    double bigger_radius_;
    point_t pos_lower_;
    double lower_radius_;
  };
}
#endif
