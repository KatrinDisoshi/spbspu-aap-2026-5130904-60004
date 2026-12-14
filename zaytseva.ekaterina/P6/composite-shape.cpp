#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace
{
  const double TWO = 2.0;
}

namespace zaytseva
{
  CompositeShape::CompositeShape() noexcept:
    figures_(nullptr),
    count_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    figures_(nullptr),
    count_(0)
  {
    if (other.count_ > 0)
    {
      figures_ = new Shape*[other.count_];
      try
      {
        for (std::size_t i = 0; i < other.count_; ++i)
        {
          figures_[i] = other.get(i).clone();
          ++count_;
        }
      }
      catch (...)
      {
        clear();
        throw;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    figures_(other.figures_),
    count_(other.count_)
  {
    other.figures_ = nullptr;
    other.count_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      std::swap(figures_, temp.figures_);
      std::swap(count_, temp.count_);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      figures_ = other.figures_;
      count_ = other.count_;
      other.figures_ = nullptr;
      other.count_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  double CompositeShape::getArea() const
  {
    double sum = 0.0;
    for (std::size_t i = 0; i < count_; ++i)
    {
      sum += figures_[i]->getArea();
    }
    return sum;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first_rect = figures_[0]->getFrameRect();
    double left = first_rect.pos.x - first_rect.width / TWO;
    double right = first_rect.pos.x + first_rect.width / TWO;
    double top = first_rect.pos.y + first_rect.height / TWO;
    double bottom = first_rect.pos.y - first_rect.height / TWO;

    for (std::size_t i = 1; i < count_; ++i)
    {
      const rectangle_t current = figures_[i]->getFrameRect();
      left = std::min(left, current.pos.x - current.width / TWO);
      right = std::max(right, current.pos.x + current.width / TWO);
      top = std::max(top, current.pos.y + current.height / TWO);
      bottom = std::min(bottom, current.pos.y - current.height / TWO);
    }

    const double w = right - left;
    const double h = top - bottom;
    return {w, h, {left + w / TWO, bottom + h / TWO}};
  }

  void CompositeShape::move(const point_t& target)
  {
    for (std::size_t i = 0; i < count_; ++i)
    {
      figures_[i]->move(target);
    }
  }

  void CompositeShape::move(double shift_x, double shift_y)
  {
    for (std::size_t i = 0; i < count_; ++i)
    {
      figures_[i]->move(shift_x, shift_y);
    }
  }

  void CompositeShape::scale(const point_t& pivot, double multiplier)
  {
    if (multiplier <= 0.0)
    {
      throw std::invalid_argument("Multiplier must be > 0");
    }

    for (std::size_t i = 0; i < count_; ++i)
    {
      const point_t old_center = figures_[i]->getFrameRect().pos;
      figures_[i]->move(pivot);
      const point_t new_center = figures_[i]->getFrameRect().pos;
      const double new_x = pivot.x + (old_center.x - pivot.x) * multiplier;
      const double new_y = pivot.y + (old_center.y - pivot.y) * multiplier;
      figures_[i]->move(new_x - new_center.x, new_y - new_center.y);
      figures_[i]->scale(multiplier);
    }
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(count_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > count_)
    {
      throw std::out_of_range("Index out of range");
    }

    Shape** const new_array = new Shape*[count_ + 1];
    try
    {
      new_array[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_array;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      new_array[i] = figures_[i];
    }
    for (std::size_t i = index; i < count_; ++i)
    {
      new_array[i + 1] = figures_[i];
    }

    delete[] figures_;
    figures_ = new_array;
    ++count_;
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
    return at(count_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(count_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= count_)
    {
      throw std::out_of_range("Index out of range");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= count_)
    {
      throw std::out_of_range("Index out of range");
    }
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *figures_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *figures_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= count_)
    {
      throw std::out_of_range("Index out of range");
    }
    delete figures_[index];
    for (std::size_t i = index; i < count_ - 1; ++i)
    {
      figures_[i] = figures_[i + 1];
    }
    --count_;
    figures_[count_] = nullptr;
    if (count_ == 0)
    {
      clear();
    }
  }

  void CompositeShape::dropFirst()
  {
    if (count_ > 0)
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
  {
    if (count_ > 0)
    {
      remove(count_ - 1);
    }
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < count_; ++i)
    {
      delete figures_[i];
    }
    delete[] figures_;
    figures_ = nullptr;
    count_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return count_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return count_ == 0;
  }
}
