#include "CompositeShape.hpp"
#include <stdexcept>

namespace pechnikov
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& a):
    shapes_(a.empty() ? nullptr : new Shape*[a.size_]),
    size_(0)
  {
    try
    {
      for (; size_ < a.size_; ++size_)
      {
        shapes_[size_] = a.shapes_[size_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }
  CompositeShape::CompositeShape(CompositeShape&& a) noexcept:
    shapes_(a.shapes_),
    size_(a.size_)
  {
    a.shapes_ = nullptr;
    a.size_ = 0;
  }
  CompositeShape& CompositeShape::operator=(const CompositeShape& a)
  {
    if (this != &a)
    {
      clear();
      shapes_ = new Shape*[a.size_];
      size_ = 0;
      try
      {
        for (; size_ < a.size_; ++size_)
        {
          shapes_[size_] = a.shapes_[size_]->clone();
        }
      }
      catch (...)
      {
        clear();
        throw;
      }
    }
    return *this;
  }
  CompositeShape& CompositeShape::operator=(CompositeShape&& a) noexcept
  {
    if (this != &a)
    {
      clear();
      shapes_ = a.shapes_;
      size_ = a.size_;

      a.shapes_ = nullptr;
      a.size_ = 0;
    }
    return *this;
  }
  CompositeShape::~CompositeShape()
  {
    clear();
  }
  double CompositeShape::getArea() const
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      area += shapes_[i]->getArea();
    }
    return area;
  }
  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    const rectangle_t first_frame = shapes_[0]->getFrameRect();
    double xmin = first_frame.pos.x - first_frame.width / 2;
    double xmax = first_frame.pos.x + first_frame.width / 2;
    double ymin = first_frame.pos.y - first_frame.height / 2;
    double ymax = first_frame.pos.y + first_frame.height / 2;

    for (std::size_t i = 0; i < size_; i++)
    {
      const rectangle_t frame = shapes_[i]->getFrameRect();

      const double left = frame.pos.x - frame.width / 2;
      const double right = frame.pos.x + frame.width / 2;
      const double bottom = frame.pos.y - frame.height / 2;
      const double top = frame.pos.y + frame.height / 2;

      if (left < xmin)
      {
        xmin = left;
      }
      if (right > xmax)
      {
        xmax = right;
      }
      if (bottom < ymin)
      {
        ymin = bottom;
      }
      if (top > ymax)
      {
        ymax = top;
      }
    }
    return {xmax - xmin, ymax - ymin, {(xmax + xmin) / 2, (ymax + ymin) / 2}};
  }
  void CompositeShape::move(const point_t& pos)
  {
    const rectangle_t frame = getFrameRect();
    move(pos.x - frame.pos.x, pos.y - frame.pos.y);
  }
  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      shapes_[i]->move(dx, dy);
    }
  }
  void CompositeShape::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("K must be positive");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; i++)
    {
      const rectangle_t rec = shapes_[i]->getFrameRect();
      const point_t oldpos = rec.pos;
      const double dx = center.x - oldpos.x;
      const double dy = center.y - oldpos.y;

      shapes_[i]->scale(k);

      shapes_[i]->move({oldpos.x + dx - k * dx, oldpos.y + dy - k * dy});
    }
  }

  void CompositeShape::add(std::size_t ind, const Shape& shape)
  {
    if (ind > size_)
    {
      throw std::out_of_range("index out dlya add");
    }
    Shape** const new_shapes = new Shape*[size_ + 1];
    try
    {
      new_shapes[ind] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }
    for (std::size_t i = 0; i < ind; i++)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = ind; i < size_; i++)
    {
      new_shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }
  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }
  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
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
    if (empty())
    {
      throw std::out_of_range("shape is empty");
    }
    return at(size_ - 1);
  }
  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("shape is empty");
    }
    return at(size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t ind)
  {
    if (ind >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return get(ind);
  }
  const Shape& CompositeShape::at(std::size_t ind) const
  {
    if (ind >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return get(ind);
  }
  Shape& CompositeShape::get(std::size_t ind) noexcept
  {
    return *shapes_[ind];
  }
  const Shape& CompositeShape::get(std::size_t ind) const noexcept
  {
    return *shapes_[ind];
  }

  void CompositeShape::remove(std::size_t ind)
  {
    if (ind >= size_)
    {
      throw std::out_of_range("ind out of range");
    }

    if (size_ == 1)
    {
      clear();
      return;
    }
    Shape** const new_shapes = new Shape*[size_ - 1];
    for (std::size_t i = 0; i < ind; i++)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = ind + 1; i < size_; i++)
    {
      new_shapes[i - 1] = shapes_[i];
    }
    delete shapes_[ind];
    delete[] shapes_;
    shapes_ = new_shapes;
    size_--;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }
  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("ind out of range");
    }
    remove(size_ - 1);
  }
  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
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
}
