#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace ryabchikov
{
  class Diamond: public Shape
  {
  public:
    Diamond(point_t center, double horizontal, double vertical);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double horizontal_;
    double vertical_;
  };
}

#endif
