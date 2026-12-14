#include "composite-shape.hpp"

#include <stdexcept>

namespace ibragimov
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
  }

  CompositeShape::CompositeShape(const CompositeShape &other)
  {
    size_ = other.size_;
    shapes_ = new Shape *[other.size_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this == &other)
    {
      return *this;
    }

    CompositeShape copy(other);

    Shape **const tmp_shapes = shapes_;
    shapes_ = copy.shapes_;
    copy.shapes_ = tmp_shapes;

    const std::size_t tmp_size = size_;
    size_ = copy.size_;
    copy.size_ = tmp_size;

    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;

    shapes_ = other.shapes_;
    size_ = other.size_;

    other.shapes_ = nullptr;
    other.size_ = 0;

    return *this;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  void CompositeShape::append(Shape *shape)
  {
    Shape **const n_shapes = new Shape *[size_ + 1];
    for (std::size_t i = 0; i < size_; ++i)
    {
      n_shapes[i] = shapes_[i];
    }
    n_shapes[size_] = shape;
    delete[] shapes_;
    shapes_ = n_shapes;
    size_ = size_ + 1;
  }

  void CompositeShape::preappend(Shape *shape)
  {
    Shape **const n_shapes = new Shape *[size_ + 1];
    for (std::size_t i = 1; i < size_ + 1; ++i)
    {
      n_shapes[i] = shapes_[i - 1];
    }
    n_shapes[0] = shape;
    delete[] shapes_;
    shapes_ = n_shapes;
    size_ = size_ + 1;
  }

  void CompositeShape::add(std::size_t index, Shape *shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index out of size");
    }

    Shape **const n_shapes = new Shape *[size_ + 1];
    for (std::size_t i = 0; i < index; ++i)
    {
      n_shapes[i] = shapes_[i];
    }

    n_shapes[index] = shape;

    for (std::size_t i = index; i < size_; ++i)
    {
      n_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = n_shapes;
    size_ = size_ + 1;
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Pusto");
    }
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Pusto");
    }
    return at(size_ - 1);
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of size");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of size");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of size");
    }

    Shape **n_shapes = nullptr;

    if (size_ > 1)
    {
      n_shapes = new Shape *[size_ - 1];
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      n_shapes[i] = shapes_[i];
    }

    delete shapes_[index];

    for (std::size_t i = index + 1; i < size_; ++i)
    {
      n_shapes[i - 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = n_shapes;
    size_ = size_ - 1;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Pusto");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;

    size_ = 0;
    shapes_ = nullptr;
  }

}
