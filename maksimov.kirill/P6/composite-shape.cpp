#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>
#include "../common/shape.hpp"

maksimov::CompositeShape::CompositeShape() noexcept:
  data_(nullptr),
  size_(0)
{}

maksimov::CompositeShape::CompositeShape(const CompositeShape &other):
  data_(new Shape *[other.size_]),
  size_(0)
{
  try
  {
    for (; size_ < other.size_; ++size_)
    {
      data_[size_] = other.data_[size_]->clone();
    }
  }
  catch (...)
  {
    clear();
    delete[] data_;
    throw;
  }
}

maksimov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  data_(other.data_),
  size_(other.size_)
{
  other.data_ = nullptr;
  other.size_ = 0;
}

maksimov::CompositeShape::~CompositeShape()
{
  clear();
  delete[] data_;
}

maksimov::CompositeShape &maksimov::CompositeShape::operator=(const CompositeShape &other)
{
  CompositeShape temp(other);
  return *this = std::move(temp);
}

maksimov::CompositeShape &maksimov::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
  }
  return *this;
}

void maksimov::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void maksimov::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void maksimov::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Add index out of range");
  }
  Shape *const copy = shape.clone();
  Shape **next = nullptr;
  try
  {
    next = new Shape *[size_ + 1];
  }
  catch (...)
  {
    delete copy;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = data_[i];
  }
  next[index] = copy;
  for (std::size_t i = index; i < size_; ++i)
  {
    next[i + 1] = data_[i];
  }
  delete[] data_;
  data_ = next;
  ++size_;
}

maksimov::Shape &maksimov::CompositeShape::first()
{
  return *data_[0];
}

const maksimov::Shape &maksimov::CompositeShape::first() const
{
  return *data_[0];
}

maksimov::Shape &maksimov::CompositeShape::last()
{
  return *data_[size_ - 1];
}

const maksimov::Shape &maksimov::CompositeShape::last() const
{
  return *data_[size_ - 1];
}

maksimov::Shape &maksimov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("At index out of range");
  }
  return *data_[index];
}

const maksimov::Shape &maksimov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("At index out of range");
  }
  return *data_[index];
}

maksimov::Shape &maksimov::CompositeShape::get(std::size_t index) noexcept
{
  return *data_[index];
}

const maksimov::Shape &maksimov::CompositeShape::get(std::size_t index) const noexcept
{
  return *data_[index];
}

void maksimov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    return;
  }
  delete data_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    data_[i] = data_[i + 1];
  }
  --size_;
}

void maksimov::CompositeShape::dropFirst()
{
  remove(0);
}

void maksimov::CompositeShape::dropLast()
{
  if (size_ > 0)
  {
    remove(size_ - 1);
  }
}

void maksimov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete data_[i];
  }
  size_ = 0;
}

std::size_t maksimov::CompositeShape::size() const noexcept
{
  return size_;
}

bool maksimov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
