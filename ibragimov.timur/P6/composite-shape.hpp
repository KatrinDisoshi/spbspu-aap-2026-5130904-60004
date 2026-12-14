#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace ibragimov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &);
    CompositeShape(CompositeShape &&) noexcept;
    CompositeShape &operator=(const CompositeShape &);
    CompositeShape &operator=(CompositeShape &&) noexcept;
    ~CompositeShape();

    std::size_t size() const;
    bool empty() const;
    void append(Shape *shape);
    void preappend(Shape *shape);
    void add(std::size_t index, Shape *shape);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();


  private:
    Shape **shapes_;
    std::size_t size_;
  };
}

#endif
