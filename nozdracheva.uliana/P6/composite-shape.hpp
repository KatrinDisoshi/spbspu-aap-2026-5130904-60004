#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "figure-array.hpp"

namespace nozdracheva
{
  class CompositeShape: public Shape, public FigureArray
  {
  public:
    CompositeShape() = default;
    CompositeShape(const CompositeShape& other) = default;
    CompositeShape(CompositeShape&& other) noexcept = default;
    CompositeShape& operator=(const CompositeShape& other) = default;
    CompositeShape& operator=(CompositeShape&& other) noexcept = default;
    ~CompositeShape() override = default;

    using FigureArray::add;
    using FigureArray::append;
    using FigureArray::preappend;

    void add(std::size_t index, const CompositeShape& shape);
    void append(const CompositeShape& shape);
    void preappend(const CompositeShape& shape);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  };
}

#endif
