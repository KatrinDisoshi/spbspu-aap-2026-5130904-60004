#include "composite-shape.hpp"

#include <new>
#include <stdexcept>

#include "../common/shape-utils.hpp"

namespace skiruta
{
  CompositeShape::CompositeShape() noexcept:
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    size_(other.size_),
    shapes_(other.size_ == 0 ? nullptr : new Shape *[other.size_])
  {
    std::size_t copied = 0;
    try
    {
      for (; copied < size_; ++copied)
      {
        shapes_[copied] = other.shapes_[copied]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t i = 0; i < copied; ++i)
      {
        delete shapes_[i];
      }
      delete[] shapes_;
      throw std::bad_alloc();
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    size_(other.size_),
    shapes_(other.shapes_)
  {
    other.size_ = 0;
    other.shapes_ = nullptr;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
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
      clear();
      swap(other);
    }
    return *this;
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
      throw std::out_of_range("index is out of range");
    }

    Shape **new_shapes = nullptr;
    Shape *cloned_shape = nullptr;
    try
    {
      new_shapes = new Shape *[size_ + 1];
      cloned_shape = shape.clone();
    }
    catch (const std::bad_alloc &)
    {
      delete[] new_shapes;
      throw std::bad_alloc();
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = cloned_shape;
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
    if (empty())
    {
      throw std::out_of_range("composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("index is out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index is out of range");
    }

    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
    shapes_[size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range("composite shape is empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("composite shape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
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

  double CompositeShape::getArea() const
  {
    return getTotalArea(shapes_, size_);
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    return getTotalFrameRect(shapes_, size_);
  }

  void CompositeShape::move(point_t p)
  {
    const rectangle_t frame = getFrameRect();
    move(p.x - frame.pos.x, p.y - frame.pos.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("factor must be positive");
    }

    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      scaleFromPoint(*shapes_[i], center, factor);
    }
  }

  Shape *CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    const std::size_t temp_size = size_;
    size_ = other.size_;
    other.size_ = temp_size;

    Shape **const temp_shapes = shapes_;
    shapes_ = other.shapes_;
    other.shapes_ = temp_shapes;
  }
}
