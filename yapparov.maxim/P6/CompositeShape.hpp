#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"

namespace yapparov
{
  class CompositeShape
  {
  private:
    Shape** shapes_;
    int size_;
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& p);
    CompositeShape(CompositeShape&& p) noexcept;
    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& p);
    CompositeShape& operator=(CompositeShape&& p) noexcept;

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(const Shape& shape, int i);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(int i);
    const Shape& at(int i) const;
    Shape& get(int i);
    const Shape& get(int i) const;
    void remove(int i);
    void dropFirst();
    void dropLast();
    void clear();
    int size() const;
    bool empty() const;
  };
}

#endif
