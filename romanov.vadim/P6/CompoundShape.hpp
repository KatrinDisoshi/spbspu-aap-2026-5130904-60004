#ifndef COMPOUND_SHAPE_HPP
#define COMPOUND_SHAPE_HPP

#include "../common/shape.hpp"

namespace romanov
{

  class CompoundShape: public Shape
  {
  private:
    Shape** shapes_;
    unsigned int size_;
    unsigned int capacity_;

    void reallocate(unsigned int new_capacity);
    void checkIndex(unsigned int index) const;

  public:
    CompoundShape();
    CompoundShape(const CompoundShape& other);
    CompoundShape(CompoundShape&& other) noexcept;
    CompoundShape& operator=(const CompoundShape& other);
    CompoundShape& operator=(CompoundShape&& other) noexcept;
    ~CompoundShape();

    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(Shape* shape, unsigned int pos);

    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;

    Shape& at(unsigned int index);
    const Shape& at(unsigned int index) const;
    Shape* get(unsigned int index);
    const Shape* get(unsigned int index) const;

    void remove(unsigned int index);
    void dropFirst();
    void dropLast();
    void clear();

    unsigned int size() const;
    bool empty() const;

    void reserve(unsigned int new_capacity);
    void shrink();
    unsigned int capacity() const;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t& new_center) override;
    void scale(double k) override;
    Shape* clone() const override;
  };

}

#endif
