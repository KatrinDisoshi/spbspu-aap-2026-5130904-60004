#include "composite-shape.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

chervov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

chervov::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(other.empty() ? nullptr : new Shape *[other.size_]),
  size_(0)
{
  try
  {
    for (; size_ < other.size_; ++size_)
    {
      shapes_[size_] = other.get(size_).clone();
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

chervov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

chervov::CompositeShape &chervov::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    *this = std::move(copy);
  }
  return *this;
}

chervov::CompositeShape &chervov::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

chervov::CompositeShape::~CompositeShape()
{
  clear();
}

double chervov::CompositeShape::getArea() const
{
  double area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    area += get(i).getArea();
  }
  return area;
}

chervov::rectangle_t chervov::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  const rectangle_t first_frame = first().getFrameRect();
  double left = first_frame.pos.x - first_frame.width / 2;
  double right = first_frame.pos.x + first_frame.width / 2;
  double bottom = first_frame.pos.y - first_frame.height / 2;
  double top = first_frame.pos.y + first_frame.height / 2;
  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t frame = get(i).getFrameRect();
    left = std::min(left, frame.pos.x - frame.width / 2);
    right = std::max(right, frame.pos.x + frame.width / 2);
    bottom = std::min(bottom, frame.pos.y - frame.height / 2);
    top = std::max(top, frame.pos.y + frame.height / 2);
  }
  return {right - left, top - bottom, {left + (right - left) / 2, bottom + (top - bottom) / 2}};
}

void chervov::CompositeShape::move(const point_t &pos)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    get(i).move(pos);
  }
}

void chervov::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    get(i).move(dx, dy);
  }
}

void chervov::CompositeShape::scale(const point_t &point, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  for (std::size_t i = 0; i < size_; ++i)
  {
    const chervov::rectangle_t frame_before = get(i).getFrameRect();
    get(i).move(point);
    const chervov::rectangle_t frame_after = get(i).getFrameRect();

    const double center_x = frame_before.pos.x - (frame_after.pos.x - point.x);
    const double center_y = frame_before.pos.y - (frame_after.pos.y - point.y);

    get(i).move(factor * (center_x - point.x), factor * (center_y - point.y));
    get(i).scale(factor);
  }
}

void chervov::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void chervov::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void chervov::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Add index out of range");
  }

  Shape **const next = new Shape *[size_ + 1];
  try
  {
    next[index] = shape.clone();
  }
  catch (...)
  {
    delete[] next;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = shapes_[i];
  }
  for (std::size_t i = index; i < size_; ++i)
  {
    next[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  ++size_;
}

chervov::Shape &chervov::CompositeShape::first()
{
  return at(0);
}

const chervov::Shape &chervov::CompositeShape::first() const
{
  return at(0);
}

chervov::Shape &chervov::CompositeShape::last()
{
  return at(empty() ? 0 : size_ - 1);
}

const chervov::Shape &chervov::CompositeShape::last() const
{
  return at(empty() ? 0 : size_ - 1);
}

chervov::Shape &chervov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Shape index out of range");
  }
  return get(index);
}

const chervov::Shape &chervov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Shape index out of range");
  }
  return get(index);
}

chervov::Shape &chervov::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const chervov::Shape &chervov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void chervov::CompositeShape::remove(std::size_t index)
{
  delete &at(index);
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  shapes_[size_] = nullptr;
  if (empty())
  {
    clear();
  }
}

void chervov::CompositeShape::dropFirst()
{
  if (!empty())
  {
    remove(0);
  }
}

void chervov::CompositeShape::dropLast()
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void chervov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t chervov::CompositeShape::size() const noexcept
{
  return size_;
}

bool chervov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
