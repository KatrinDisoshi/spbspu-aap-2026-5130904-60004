#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace semenets {
  class CompositeShape {
    Shape **shapes_;
    size_t size_;

  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;
    ~CompositeShape();

    double getArea() const;
    rectangle_t getFrameRect() const;
    void move(const point_t &pos);
    void move(double dx, double dy);
    void scale(const point_t &p, double f);

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(std::size_t index, const Shape &shape);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;

    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index) noexcept;
    const Shape &get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void swap(CompositeShape &other) noexcept;
  };
}

#endif
