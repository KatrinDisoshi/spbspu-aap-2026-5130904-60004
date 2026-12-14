#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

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
      figures_ = new Shape * [other.count_];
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
        eraseAll();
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
      eraseAll();
      figures_ = other.figures_;
      count_ = other.count_;
      other.figures_ = nullptr;
      other.count_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    eraseAll();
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
    if (isEmpty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    rectangle_t first = figures_[0]->getFrameRect();
    double left = first.pos.x - first.width / 2.0;
    double right = first.pos.x + first.width / 2.0;
    double top = first.pos.y + first.height / 2.0;
    double bottom = first.pos.y - first.height / 2.0;

    for (std::size_t i = 1; i < count_; ++i)
    {
      rectangle_t current = figures_[i]->getFrameRect();
      left = std::min(left, current.pos.x - current.width / 2.0);
      right = std::max(right, current.pos.x + current.width / 2.0);
      top = std::max(top, current.pos.y + current.height / 2.0);
      bottom = std::min(bottom, current.pos.y - current.height / 2.0);
    }

    double w = right - left;
    double h = top - bottom;
    return {w, h, {left + w / 2.0, bottom + h / 2.0}};
  }

  void CompositeShape::move(const point_t& target)
  {
    for (std::size_t i = 0; i < count_; ++i)
    {
      figures_[i]->move(target);
    }
  }

  void CompositeShape::move(double shiftX, double shiftY)
  {
    for (std::size_t i = 0; i < count_; ++i)
    {
      figures_[i]->move(shiftX, shiftY);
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
      point_t oldCenter = figures_[i]->getFrameRect().pos;
      figures_[i]->move(pivot);
      point_t newCenter = figures_[i]->getFrameRect().pos;
      double newX = pivot.x + (oldCenter.x - pivot.x) * multiplier;
      double newY = pivot.y + (oldCenter.y - pivot.y) * multiplier;
      figures_[i]->move(newX - newCenter.x, newY - newCenter.y);
      figures_[i]->scale(multiplier);
    }
  }

  void CompositeShape::pushFront(const Shape& shape)
  {
    insertAt(0, shape);
  }

  void CompositeShape::pushBack(const Shape& shape)
  {
    insertAt(count_, shape);
  }

  void CompositeShape::insertAt(std::size_t index, const Shape& shape)
  {
    if (index > count_)
    {
      throw std::out_of_range("Index out of range");
    }

    Shape** newArray = new Shape * [count_ + 1];
    try
    {
      newArray[index] = shape.clone();
    }
    catch (...)
    {
      delete[] newArray;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      newArray[i] = figures_[i];
    }
    for (std::size_t i = index; i < count_; ++i)
    {
      newArray[i + 1] = figures_[i];
    }

    delete[] figures_;
    figures_ = newArray;
    ++count_;
  }

  Shape& CompositeShape::getFirst()
  {
    return at(0);
  }

  const Shape& CompositeShape::getFirst() const
  {
    return at(0);
  }

  Shape& CompositeShape::getLast()
  {
    return at(count_ - 1);
  }

  const Shape& CompositeShape::getLast() const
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

  void CompositeShape::eraseAt(std::size_t index)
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
      eraseAll();
    }
  }

  void CompositeShape::popFront()
  {
    if (count_ > 0)
    {
      eraseAt(0);
    }
  }

  void CompositeShape::popBack()
  {
    if (count_ > 0)
    {
      eraseAt(count_ - 1);
    }
  }

  void CompositeShape::eraseAll() noexcept
  {
    for (std::size_t i = 0; i < count_; ++i)
    {
      delete figures_[i];
    }
    delete[] figures_;
    figures_ = nullptr;
    count_ = 0;
  }

  std::size_t CompositeShape::getSize() const noexcept
  {
    return count_;
  }

  bool CompositeShape::isEmpty() const noexcept
  {
    return count_ == 0;
  }
}
