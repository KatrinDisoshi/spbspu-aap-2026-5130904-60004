#include "CompositeShape.hpp"
#include <stdexcept>
#include <limits>
#include <algorithm>

namespace serdyukov
{
  constexpr double half = 0.5;

  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    Shape** const new_shapes = new Shape* [other.capacity_]
    {
    };
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      new_shapes[i] = (*other.shapes_[i]).clone();
    }

    shapes_ = new_shapes;
    size_ = other.size_;
    capacity_ = other.capacity_;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }
    CompositeShape copy(other);
    (*this).swap(copy);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    clear();
    delete[] shapes_;

    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.capacity_ = 0;
    other.size_ = 0;
    other.shapes_ = nullptr;

    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    Shape** const shapes = shapes_;
    shapes_ = other.shapes_;
    other.shapes_ = shapes;

    const std::size_t current_size = size_;
    size_ = other.size_;
    other.size_ = current_size;

    const std::size_t current_capacity = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = current_capacity;
  }

  void CompositeShape::insert(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index of insertion is out of range");
    }
    if (size_ == std::numeric_limits< std::size_t >::max())
    {
      throw std::length_error("CompositeShape is too large");
    }

    Shape* const new_shape = shape.clone();

    if (size_ == capacity_)
    {
      const std::size_t new_capacity = capacity_ + 1;
      reserve(new_capacity);
    }

    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }

    shapes_[index] = new_shape;
    ++size_;
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    insert(0, shape);
  }

  void CompositeShape::preappend(const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add nullptr");
    }
    preappend(*shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    insert(size_, shape);
  }

  void CompositeShape::append(const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add a null shape");
    }

    append(*shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    insert(index, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add a null shape");
    }

    add(index, *shape);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (empty() || index >= size_)
    {
      throw std::out_of_range("CompositeShape index is out of range");
    }

    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (empty() || index >= size_)
    {
      throw std::out_of_range("CompositeShape index is out of range");
    }

    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape removal index is out of range");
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
    if (!empty())
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    if (size_ > 0)
    {
      return false;
    }
    return true;
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }

    Shape** const new_shapes = new Shape*[new_capacity];

    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    delete[] shapes_;

    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }

    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }

    Shape** const new_shapes = new Shape*[size_];

    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  double CompositeShape::getArea() const
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total_area += (*shapes_[i]).getArea();
    }

    return total_area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("Empty CompositeShape has no frame");
    }
    const rectangle_t first_frame = (*shapes_[0]).getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width * half;
    double max_x = first_frame.pos.x + first_frame.width * half;
    double max_y = first_frame.pos.y + first_frame.height * half;
    double min_y = first_frame.pos.y - first_frame.height * half;

    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t frame = (*shapes_[i]).getFrameRect();

      min_x = std::min(min_x, frame.pos.x - frame.width * half);
      max_x = std::max(max_x, frame.pos.x + frame.width * half);
      min_y = std::min(min_y, frame.pos.y - frame.height * half);
      max_y = std::max(max_y, frame.pos.y + frame.height * half);
    }
    const point_t frame_center{(min_x + max_x) * half, (min_y + max_y) * half};

    return rectangle_t(max_x - min_x, max_y - min_y, frame_center);
  }

  void CompositeShape::move(const point_t& point)
  {
    if (empty())
    {
      return;
    }
    const point_t center = getFrameRect().pos;

    const double dx = point.x - center.x;
    const double dy = point.y - center.y;

    move(dx, dy);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      (*shapes_[i]).move(dx, dy);
    }
  }
  void CompositeShape::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    if (empty())
    {
      return;
    }

    const point_t composite_center = (*this).getFrameRect().pos;

    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t old_center = (*shapes_[i]).getFrameRect().pos;

      (*shapes_[i]).scale(coefficient);

      const point_t new_center{composite_center.x + (old_center.x - composite_center.x) * coefficient,
          composite_center.y + (old_center.y - composite_center.y) * coefficient};

      (*shapes_[i]).move(new_center);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }

    size_ = 0;
  }
}
