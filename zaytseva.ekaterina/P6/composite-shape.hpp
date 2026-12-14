#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace zaytseva
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();

    double getArea() const;
    rectangle_t getFrameRect() const;
    void move(const point_t& target);
    void move(double shift_x, double shift_y);
    void scale(const point_t& pivot, double multiplier);

    void pushFront(const Shape& shape);
    void pushBack(const Shape& shape);
    void insertAt(std::size_t index, const Shape& shape);

    Shape& getFirst();
    const Shape& getFirst() const;
    Shape& getLast();
    const Shape& getLast() const;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    void eraseAt(std::size_t index);
    void popFront();
    void popBack();
    void eraseAll() noexcept;

    std::size_t getSize() const noexcept;
    bool isEmpty() const noexcept;

  private:
    Shape** figures_;
    std::size_t count_;
  };
}

#endif
