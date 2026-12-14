#include "composite-shape.hpp"
#include <cstddef>
#include <new>
#include <stdexcept>
#include <utility>

namespace dorofeev {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0) {
      return;
    }
    Shape **const copy = new (std::nothrow) Shape *[other.size_];
    if (copy == nullptr) {
      throw std::bad_alloc();
    }
    std::size_t created = 0;
    try {
      for (; created < other.size_; ++created) {
        copy[created] = other.shapes_[created]->clone();
      }
    } catch (...) {
      for (std::size_t i = 0; i < created; ++i) {
        delete copy[i];
      }
      delete[] copy;
      throw;
    }
    shapes_ = copy;
    size_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other) {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other) {
      CompositeShape moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_) {
      throw std::out_of_range("CompositeShape::add: index is out of range");
    }
    Shape *const copy = shape.clone();
    Shape **const bigger = new (std::nothrow) Shape *[size_ + 1];
    if (bigger == nullptr) {
      delete copy;
      throw std::bad_alloc();
    }
    for (std::size_t i = 0; i < index; ++i) {
      bigger[i] = shapes_[i];
    }
    bigger[index] = copy;
    for (std::size_t i = index; i < size_; ++i) {
      bigger[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = bigger;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    if (size_ == 0) {
      throw std::out_of_range("CompositeShape::last: shape is empty");
    }
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    if (size_ == 0) {
      throw std::out_of_range("CompositeShape::last: shape is empty");
    }
    return at(size_ - 1);
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape::remove: index is out of range");
    }
    Shape **smaller = nullptr;
    if (size_ > 1) {
      smaller = new (std::nothrow) Shape *[size_ - 1];
      if (smaller == nullptr) {
        throw std::bad_alloc();
      }
    }
    for (std::size_t i = 0; i < index; ++i) {
      smaller[i] = shapes_[i];
    }
    for (std::size_t i = index + 1; i < size_; ++i) {
      smaller[i - 1] = shapes_[i];
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = smaller;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (size_ == 0) {
      throw std::out_of_range("CompositeShape::dropFirst: shape is empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0) {
      throw std::out_of_range("CompositeShape::dropLast: shape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
