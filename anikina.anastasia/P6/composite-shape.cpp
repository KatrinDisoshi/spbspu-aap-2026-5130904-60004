#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

namespace anikina
{
  namespace
  {
    void destroy(Shape **shapes, std::size_t count) noexcept
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        delete shapes[i];
      }
      delete[] shapes;
    }
  }

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    Shape **const copy = new Shape *[other.size_];
    std::size_t created = 0;

    try
    {
      for (; created < other.size_; ++created)
      {
        copy[created] = other.shapes_[created]->clone();
      }
    }
    catch (...)
    {
      destroy(copy, created);
      throw;
    }

    shapes_ = copy;
    size_ = other.size_;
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
    if (this != &other)
    {
      CompositeShape temp(other);
      swap(temp);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      CompositeShape temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape::add: index is out of range");
    }

    Shape *const new_shape = shape.clone();
    Shape **new_shapes = nullptr;

    try
    {
      new_shapes = new Shape *[size_ + 1];
    }
    catch (...)
    {
      delete new_shape;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    new_shapes[index] = new_shape;

    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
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
      throw std::out_of_range("CompositeShape::last: composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape::last: composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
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
      throw std::out_of_range("CompositeShape::remove: index is out of range");
    }

    delete shapes_[index];

    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }

    --size_;

    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
    }
  }

  void CompositeShape::dropFirst()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape::dropFirst: composite shape is empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape::dropLast: composite shape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    destroy(shapes_, size_);
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
