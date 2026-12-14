#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <iostream>
#include "../common/shape.hpp"

namespace pechnikov
{
  class CompositeShape
  {
  private:
    Shape** shapes_;
    std::size_t size_;
  public:
    CompositeShape();
    CompositeShape(const CompositeShape&);
    CompositeShape(CompositeShape&&) noexcept;
    CompositeShape& operator=(const CompositeShape&);
    CompositeShape& operator=(CompositeShape&&) noexcept;
    ~CompositeShape();

    double getArea() const;
    rectangle_t getFrameRect() const;
    void move(const point_t& pos);
    void move(double dx, double dy);
    void scale(double k);

    void add(std::size_t ind, const Shape& shape);
    void preappend(const Shape& shape);
    void append(const Shape& shape);

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

    Shape& at(std::size_t);
    const Shape& at(std::size_t) const;
    Shape& get(std::size_t) noexcept;
    const Shape& get(std::size_t) const noexcept;

    void remove(std::size_t);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
  };
}

#endif
