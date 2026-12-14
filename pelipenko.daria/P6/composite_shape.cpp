#include "composite_shape.hpp"
#include <stdexcept>
#include <utility>

namespace
{
  constexpr double kHalf = 2.0;

  void destroy(pelipenko::Shape **shapes, std::size_t count) noexcept
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }
}

pelipenko::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

pelipenko::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }
  Shape **const copy = new Shape *[other.size_];
  std::size_t i = 0;
  try
  {
    for (; i < other.size_; ++i)
    {
      copy[i] = other.shapes_[i]->clone();
    }
  }
  catch (...)
  {
    destroy(copy, i);
    throw;
  }
  shapes_ = copy;
  size_ = other.size_;
}

pelipenko::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(nullptr),
  size_(0)
{
  swap(other);
}

pelipenko::CompositeShape::~CompositeShape()
{
  destroy(shapes_, size_);
}

pelipenko::CompositeShape &pelipenko::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

pelipenko::CompositeShape &pelipenko::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    swap(other);
  }
  return *this;
}

double pelipenko::CompositeShape::getArea() const
{
  double sum = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    sum += shapes_[i]->getArea();
  }
  return sum;
}

pelipenko::rectangle_t pelipenko::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape: empty");
  }
  const std::size_t first_idx = 0;
  rectangle_t frame = shapes_[first_idx]->getFrameRect();
  double min_x = frame.pos.x - (frame.width / kHalf);
  double max_x = frame.pos.x + (frame.width / kHalf);
  double min_y = frame.pos.y - (frame.height / kHalf);
  double max_y = frame.pos.y + (frame.height / kHalf);

  for (std::size_t i = 1; i < size_; ++i)
  {
    frame = shapes_[i]->getFrameRect();
    const double left = frame.pos.x - (frame.width / kHalf);
    const double right = frame.pos.x + (frame.width / kHalf);
    const double bottom = frame.pos.y - (frame.height / kHalf);
    const double top = frame.pos.y + (frame.height / kHalf);

    min_x = (left < min_x) ? left : min_x;
    max_x = (right > max_x) ? right : max_x;
    min_y = (bottom < min_y) ? bottom : min_y;
    max_y = (top > max_y) ? top : max_y;
  }

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / kHalf, (min_y + max_y) / kHalf}};
}

void pelipenko::CompositeShape::move(const point_t &pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void pelipenko::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    at(i).move(dx, dy);
  }
}

void pelipenko::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("CompositeShape: factor must be > 0");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    Shape &shape = at(i);
    const point_t before = shape.getFrameRect().pos;
    shape.scale(factor);
    const point_t after = shape.getFrameRect().pos;
    const double target_x = center.x + ((before.x - center.x) * factor);
    const double target_y = center.y + ((before.y - center.y) * factor);
    shape.move(target_x - after.x, target_y - after.y);
  }
}

pelipenko::Shape *pelipenko::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void pelipenko::CompositeShape::preappend(const Shape &shape)
{
  insert(0, shape.clone());
}

void pelipenko::CompositeShape::append(const Shape &shape)
{
  insert(size_, shape.clone());
}

void pelipenko::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape: index out of range");
  }
  insert(index, shape.clone());
}

pelipenko::Shape &pelipenko::CompositeShape::first()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape: empty");
  }
  const std::size_t first_idx = 0;
  return *shapes_[first_idx];
}

const pelipenko::Shape &pelipenko::CompositeShape::first() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape: empty");
  }
  const std::size_t first_idx = 0;
  return *shapes_[first_idx];
}

pelipenko::Shape &pelipenko::CompositeShape::last()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape: empty");
  }
  return *shapes_[size_ - 1];
}

const pelipenko::Shape &pelipenko::CompositeShape::last() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape: empty");
  }
  return *shapes_[size_ - 1];
}

pelipenko::Shape &pelipenko::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: index out of range");
  }
  return *shapes_[index];
}

const pelipenko::Shape &pelipenko::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: index out of range");
  }
  return *shapes_[index];
}

pelipenko::Shape &pelipenko::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const pelipenko::Shape &pelipenko::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

void pelipenko::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: index out of range");
  }
  Shape *const removed = shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  delete removed;
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void pelipenko::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape: empty");
  }
  remove(0);
}

void pelipenko::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape: empty");
  }
  remove(size_ - 1);
}

void pelipenko::CompositeShape::clear() noexcept
{
  destroy(shapes_, size_);
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t pelipenko::CompositeShape::size() const noexcept
{
  return size_;
}

bool pelipenko::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void pelipenko::CompositeShape::swap(CompositeShape &other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

void pelipenko::CompositeShape::insert(std::size_t index, Shape *shape)
{
  Shape **grown = nullptr;
  try
  {
    grown = new Shape *[size_ + 1];
  }
  catch (...)
  {
    delete shape;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    grown[i] = shapes_[i];
  }
  grown[index] = shape;
  for (std::size_t i = index; i < size_; ++i)
  {
    grown[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = grown;
  ++size_;
}
