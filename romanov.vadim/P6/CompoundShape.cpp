#include "CompoundShape.hpp"
#include "../common/constants.hpp"
#include <stdexcept>
#include <limits>

namespace romanov
{

  const unsigned int kDefaultCapacity = 4;

  CompoundShape::CompoundShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompoundShape::CompoundShape(const CompoundShape& other):
    shapes_(nullptr),
    size_(other.size_),
    capacity_(other.size_)
  {
    if (size_ > 0)
    {
      shapes_ = new Shape*[capacity_];
      for (unsigned int i = 0; i < size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
      }
    }
  }

  CompoundShape::CompoundShape(CompoundShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompoundShape& CompoundShape::operator=(const CompoundShape& other)
  {
    if (this != &other)
    {
      Shape** new_shapes = nullptr;
      const unsigned int new_size = other.size_;
      const unsigned int new_capacity = other.size_;

      if (new_size > 0)
      {
        new_shapes = new Shape*[new_capacity];
        for (unsigned int i = 0; i < new_size; ++i)
        {
          new_shapes[i] = other.shapes_[i]->clone();
        }
      }

      for (unsigned int i = 0; i < size_; ++i)
      {
        delete shapes_[i];
      }
      delete[] shapes_;

      shapes_ = new_shapes;
      size_ = new_size;
      capacity_ = new_capacity;
    }
    return *this;
  }

  CompoundShape& CompoundShape::operator=(CompoundShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  CompoundShape::~CompoundShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompoundShape::reallocate(unsigned int new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape** const new_shapes = new Shape*[new_capacity];
    for (unsigned int i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompoundShape::checkIndex(unsigned int index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompoundShape::at: index out of range");
    }
  }

  void CompoundShape::preappend(Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompoundShape::preappend: shape is null");
    }
    if (size_ == capacity_)
    {
      reallocate(capacity_ == 0 ? kDefaultCapacity : capacity_ * 2);
    }
    for (unsigned int i = size_; i > 0; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[0] = shape;
    size_++;
  }

  void CompoundShape::append(Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompoundShape::append: shape is null");
    }
    if (size_ == capacity_)
    {
      reallocate(capacity_ == 0 ? kDefaultCapacity : capacity_ * 2);
    }
    shapes_[size_] = shape;
    size_++;
  }

  void CompoundShape::add(Shape* shape, unsigned int pos)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompoundShape::add: shape is null");
    }
    if (pos > size_)
    {
      throw std::out_of_range("CompoundShape::add: position out of range");
    }
    if (size_ == capacity_)
    {
      reallocate(capacity_ == 0 ? kDefaultCapacity : capacity_ * 2);
    }
    for (unsigned int i = size_; i > pos; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[pos] = shape;
    size_++;
  }

  Shape& CompoundShape::last()
  {
    if (size_ == 0)
    {
      throw std::logic_error("CompoundShape::last: shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompoundShape::last() const
  {
    if (size_ == 0)
    {
      throw std::logic_error("CompoundShape::last: shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompoundShape::first()
  {
    if (size_ == 0)
    {
      throw std::logic_error("CompoundShape::first: shape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompoundShape::first() const
  {
    if (size_ == 0)
    {
      throw std::logic_error("CompoundShape::first: shape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompoundShape::at(unsigned int index)
  {
    checkIndex(index);
    return *shapes_[index];
  }

  const Shape& CompoundShape::at(unsigned int index) const
  {
    checkIndex(index);
    return *shapes_[index];
  }

  Shape* CompoundShape::get(unsigned int index)
  {
    if (index >= size_)
    {
      return nullptr;
    }
    return shapes_[index];
  }

  const Shape* CompoundShape::get(unsigned int index) const
  {
    if (index >= size_)
    {
      return nullptr;
    }
    return shapes_[index];
  }

  void CompoundShape::remove(unsigned int index)
  {
    checkIndex(index);
    delete shapes_[index];
    for (unsigned int i = index; i < size_ - 1; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    size_--;
  }

  void CompoundShape::dropFirst()
  {
    if (size_ == 0)
    {
      throw std::logic_error("CompoundShape::dropFirst: shape is empty");
    }
    remove(0);
  }

  void CompoundShape::dropLast()
  {
    if (size_ == 0)
    {
      throw std::logic_error("CompoundShape::dropLast: shape is empty");
    }
    remove(size_ - 1);
  }

  void CompoundShape::clear()
  {
    for (unsigned int i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    size_ = 0;
  }

  unsigned int CompoundShape::size() const
  {
    return size_;
  }

  bool CompoundShape::empty() const
  {
    return size_ == 0;
  }

  void CompoundShape::reserve(unsigned int new_capacity)
  {
    reallocate(new_capacity);
  }

  void CompoundShape::shrink()
  {
    if (size_ < capacity_)
    {
      reallocate(size_);
    }
  }

  unsigned int CompoundShape::capacity() const
  {
    return capacity_;
  }

  double CompoundShape::getArea() const
  {
    double total_area = 0.0;
    for (unsigned int i = 0; i < size_; ++i)
    {
      total_area += shapes_[i]->getArea();
    }
    return total_area;
  }

  rectangle_t CompoundShape::getFrameRect() const
  {
    if (size_ == 0)
    {
      throw std::logic_error("CompoundShape::getFrameRect: shape is empty");
    }
    double min_x = std::numeric_limits< double >::max();
    double min_y = std::numeric_limits< double >::max();
    double max_x = std::numeric_limits< double >::lowest();
    double max_y = std::numeric_limits< double >::lowest();

    for (unsigned int i = 0; i < size_; ++i)
    {
      const rectangle_t rect = shapes_[i]->getFrameRect();
      const double r_min_x = rect.getPos().getX() - rect.getWidth() / kTwo;
      const double r_min_y = rect.getPos().getY() - rect.getHeight() / kTwo;
      const double r_max_x = rect.getPos().getX() + rect.getWidth() / kTwo;
      const double r_max_y = rect.getPos().getY() + rect.getHeight() / kTwo;

      if (r_min_x < min_x)
      {
        min_x = r_min_x;
      }
      if (r_min_y < min_y)
      {
        min_y = r_min_y;
      }
      if (r_max_x > max_x)
      {
        max_x = r_max_x;
      }
      if (r_max_y > max_y)
      {
        max_y = r_max_y;
      }
    }

    return rectangle_t(max_x - min_x, max_y - min_y, point_t((min_x + max_x) / kTwo, (min_y + max_y) / kTwo));
  }

  void CompoundShape::move(double dx, double dy)
  {
    for (unsigned int i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompoundShape::move(const point_t& new_center)
  {
    const rectangle_t frame = getFrameRect();
    const double dx = new_center.getX() - frame.getPos().getX();
    const double dy = new_center.getY() - frame.getPos().getY();
    move(dx, dy);
  }

  void CompoundShape::scale(double k)
  {
    for (unsigned int i = 0; i < size_; ++i)
    {
      shapes_[i]->scale(k);
    }
  }

  Shape* CompoundShape::clone() const
  {
    return new CompoundShape(*this);
  }

}
