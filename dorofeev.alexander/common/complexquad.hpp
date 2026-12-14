#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP
#include "shape.hpp"

namespace dorofeev {
  class Complexquad: public Shape {
  private:
    point_t a_;
    point_t b_;
    point_t c_;
    point_t d_;

  public:
    Complexquad(const point_t &a, const point_t &b, const point_t &c, const point_t &d);

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t &point) override;
    void move(double dx, double dy) override;

    Shape *clone() const override;

    void scale(double coefficient) override;
  };
}

#endif
