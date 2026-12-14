#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace serdyukov
{
  class CompositeShape: public Shape
  {
  private:
    Shape** shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void insert(std::size_t index, const Shape& shape);
    void swap(CompositeShape& other) noexcept;

  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    ~CompositeShape() override;

    void preappend(const Shape& shape);
    void preappend(const Shape* shape);

    void append(const Shape& shape);
    void append(const Shape* shape);

    void add(std::size_t index, const Shape& shape);
    void add(std::size_t index, const Shape* shape);

    Shape& first();
    const Shape& first() const;

    Shape& last();
    const Shape& last() const;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

    Shape* clone() const override;
  };
}

#endif
