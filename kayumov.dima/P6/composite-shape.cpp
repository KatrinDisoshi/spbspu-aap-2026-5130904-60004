#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace
{
  void destroyShapes(kayumov::Shape** shapes, size_t count) noexcept
  {
    if (!shapes)
    {
      return;
    }
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }
}

kayumov::CompositeShape::CompositeShape():
  size_(0),
  shapes_(nullptr)
{}

kayumov::CompositeShape::CompositeShape(const CompositeShape& other):
  size_(other.size_),
  shapes_(other.size_ > 0 ? new Shape*[other.size_] : nullptr)
{
  size_t created = 0;
  try
  {
    for (; created < size_; ++created)
    {
      shapes_[created] = other.shapes_[created]->clone();
    }
  }
  catch (...)
  {
    destroyShapes(shapes_, created);
    throw;
  }
}

kayumov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  size_(other.size_),
  shapes_(other.shapes_)
{
  other.size_ = 0;
  other.shapes_ = nullptr;
}

kayumov::CompositeShape::~CompositeShape()
{
  clear();
}

kayumov::CompositeShape& kayumov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

kayumov::CompositeShape& kayumov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void kayumov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void kayumov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void kayumov::CompositeShape::add(size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  Shape** const new_shapes = new Shape*[size_ + 1];
  Shape* cloned = nullptr;
  try
  {
    cloned = shape.clone();
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }
  for (size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = cloned;
  for (size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

kayumov::Shape& kayumov::CompositeShape::first()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).first());
}

const kayumov::Shape& kayumov::CompositeShape::first() const
{
  return at(0);
}

kayumov::Shape& kayumov::CompositeShape::last()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).last());
}

const kayumov::Shape& kayumov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

kayumov::Shape& kayumov::CompositeShape::at(size_t index)
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
}

const kayumov::Shape& kayumov::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *(shapes_[index]);
}

kayumov::Shape& kayumov::CompositeShape::get(size_t index) noexcept
{
  return *(shapes_[index]);
}

const kayumov::Shape& kayumov::CompositeShape::get(size_t index) const noexcept
{
  return *(shapes_[index]);
}

void kayumov::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (size_ == 1)
  {
    clear();
    return;
  }
  Shape** const new_shapes = new Shape*[size_ - 1];
  for (size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (size_t i = index + 1; i < size_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void kayumov::CompositeShape::dropFirst()
{
  remove(0);
}

void kayumov::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void kayumov::CompositeShape::clear() noexcept
{
  destroyShapes(shapes_, size_);
  shapes_ = nullptr;
  size_ = 0;
}

size_t kayumov::CompositeShape::size() const noexcept
{
  return size_;
}

bool kayumov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void kayumov::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(size_, other.size_);
  std::swap(shapes_, other.shapes_);
}
