#include "CompositeShape.hpp"
#include <stdexcept>

namespace yapparov
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& p):
    shapes_(nullptr),
    size_(0)
  {
    if (p.size_ > 0)
    {
      shapes_ = new Shape*[p.size_];
      try
      {
        for (int i = 0; i < p.size_; ++i)
        {
          shapes_[i] = p.shapes_[i]->clone();
          ++size_;
        }
      }
      catch (...)
      {
        clear();
        throw;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& p) noexcept:
    shapes_(p.shapes_),
    size_(p.size_)
  {
    p.shapes_ = nullptr;
    p.size_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& p)
  {
    if (this != &p)
    {
      CompositeShape t(p);
      clear();
      shapes_ = t.shapes_;
      size_ = t.size_;
      t.shapes_ = nullptr;
      t.size_ = 0;
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& p) noexcept
  {
    if (this != &p)
    {
      clear();
      shapes_ = p.shapes_;
      size_ = p.size_;
      p.shapes_ = nullptr;
      p.size_ = 0;
    }
    return *this;
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(const Shape& shape, int i)
  {
    if (i < 0 || i > size_)
    {
      throw std::out_of_range("invalid index");
    }
    Shape** const new_shapes = new Shape*[size_ + 1];
    try
    {
      Shape* const new_shape = shape.clone();
      for (int j = 0; j < i; ++j)
      {
        new_shapes[j] = shapes_[j];
      }
      new_shapes[i] = new_shape;
      for (int j = i; j < size_; ++j)
      {
        new_shapes[j + 1] = shapes_[j];
      }
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape& CompositeShape::at(int i)
  {
    if (i < 0 || i >= size_)
    {
      throw std::out_of_range("invalid index");
    }
    return *shapes_[i];
  }

  const Shape& CompositeShape::at(int i) const
  {
    if (i < 0 || i >= size_)
    {
      throw std::out_of_range("invalid index");
    }
    return *shapes_[i];
  }

  Shape& CompositeShape::get(int i)
  {
    return at(i);
  }

  const Shape& CompositeShape::get(int i) const
  {
    return at(i);
  }

  void CompositeShape::remove(int i)
  {
    if (i < 0 || i >= size_)
    {
      throw std::out_of_range("invalid index");
    }
    delete shapes_[i];
    for (int j = i; j < size_ - 1; ++j)
    {
      shapes_[j] = shapes_[j + 1];
    }
    size_ = size_ - 1;
    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (int i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  int CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
}
