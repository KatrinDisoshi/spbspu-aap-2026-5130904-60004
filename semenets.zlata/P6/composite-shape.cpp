#include "composite-shape.hpp"
#include "../common/shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace semenets {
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
    Shape **const cop = new Shape *[other.size_];
    size_t i = 0;
    try {
      for (; i < other.size_; i++) {
        cop[i] = other.shapes_[i]->clone();
      }
    } catch (...) {
      for (size_t j = 0; j < i; ++j) {
        delete cop[j];
      }
      delete[] cop;
      throw;
    }
    shapes_ = cop;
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
      CompositeShape temp(other);
      swap(temp);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other) {
      clear();
      swap(other);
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
    for (std::size_t i = 0; i < size_; ++i) {
      area += get(i).getArea();
    }
    return area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty()) {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t f = first().getFrameRect();
    double min_x = f.pos.x - f.width / 2;
    double max_x = f.pos.x + f.width / 2;
    double min_y = f.pos.y - f.height / 2;
    double max_y = f.pos.y + f.height / 2;
    for (size_t i = 1; i < size_; ++i) {
      f = get(i).getFrameRect();
      min_x = std::min(min_x, f.pos.x - f.width / 2);
      max_x = std::max(max_x, f.pos.x + f.width / 2);
      min_y = std::min(min_y, f.pos.y - f.height / 2);
      max_y = std::max(max_y, f.pos.y + f.height / 2);
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
  }

  void CompositeShape::move(const point_t &pos)
  {
    const point_t c = getFrameRect().pos;
    move(pos.x - c.x, pos.y - c.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i) {
      get(i).move(dx, dy);
    }
  }

  void CompositeShape::scale(const point_t &p, double f)
  {
    if (!(f > 0.0)) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (size_t i = 0; i < size_; ++i) {
      Shape &s = *shapes_[i];
      const point_t before = s.getFrameRect().pos;
      s.move(p);
      const point_t after = s.getFrameRect().pos;
      s.scale(f);
      s.move((before.x - after.x) * f, (before.y - after.y) * f);
    }
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(size_t index, const Shape &shape)
  {
    if (index > size_) {
      throw std::out_of_range("CompositeShape::add: index out of range");
    }
    Shape **const cop = new Shape *[size_ + 1];
    Shape *c = nullptr;
    try {
      c = shape.clone();
    } catch (...) {
      delete[] cop;
      throw;
    }
    for (size_t i = 0; i < index; i++) {
      cop[i] = shapes_[i];
    }
    cop[index] = c;
    for (size_t i = index; i < size_; i++) {
      cop[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = cop;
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
    if (empty()) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (empty()) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    delete shapes_[index];
    for (size_t i = index + 1; i < size_; ++i) {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
    if (size_ == 0) {
      delete[] shapes_;
      shapes_ = nullptr;
    }
  }

  void CompositeShape::dropFirst()
  {
    if (empty()) {
      throw std::out_of_range("composite shape is empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::dropLast: empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
