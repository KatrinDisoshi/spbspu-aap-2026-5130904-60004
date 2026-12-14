#include "figure-array.hpp"
#include <stdexcept>
#include <utility>

namespace nozdracheva
{
  FigureArray::FigureArray():
    shapes_(nullptr),
    size_(0)
  {}

  FigureArray::FigureArray(const FigureArray& other):
    FigureArray()
  {
    if (other.size_ == 0)
    {
      return;
    }
    shapes_ = new Shape*[other.size_]();
    size_ = other.size_;
    try
    {
      for (std::size_t i = 0; i < size_; ++i)
      {
        std::size_t j = 0;
        while (j < i && other.shapes_[j] != other.shapes_[i])
        {
          ++j;
        }
        if (j < i)
        {
          shapes_[i] = shapes_[j];
        }
        else
        {
          shapes_[i] = other.shapes_[i]->clone();
        }
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  FigureArray::FigureArray(FigureArray&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  FigureArray& FigureArray::operator=(const FigureArray& other)
  {
    if (this != &other)
    {
      FigureArray copy(other);
      swap(copy);
    }
    return *this;
  }

  FigureArray& FigureArray::operator=(FigureArray&& other) noexcept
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

  FigureArray::~FigureArray()
  {
    clear();
  }

  void FigureArray::swap(FigureArray& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }

  std::size_t FigureArray::size() const noexcept
  {
    return size_;
  }

  bool FigureArray::empty() const noexcept
  {
    return size_ == 0;
  }

  Shape& FigureArray::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
    return *shapes_[index];
  }

  const Shape& FigureArray::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
    return *shapes_[index];
  }

  Shape& FigureArray::get(std::size_t index)
  {
    return at(index);
  }

  const Shape& FigureArray::get(std::size_t index) const
  {
    return at(index);
  }

  Shape& FigureArray::first()
  {
    return at(0);
  }

  const Shape& FigureArray::first() const
  {
    return at(0);
  }

  Shape& FigureArray::last()
  {
    if (empty())
    {
      throw std::out_of_range("Empty figure array");
    }
    return at(size_ - 1);
  }

  const Shape& FigureArray::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Empty figure array");
    }
    return at(size_ - 1);
  }

  void FigureArray::insertOne(std::size_t index, Shape* shape, bool owned)
  {
    if (index > size_)
    {
      if (owned)
      {
        delete shape;
      }
      throw std::out_of_range("Invalid insertion index");
    }
    if (!shape)
    {
      throw std::invalid_argument("Null shape");
    }
    Shape* stored = shape;
    bool newly_owned = owned;
    if (!owned)
    {
      if (!contains(shape))
      {
        stored = shape->clone();
        newly_owned = true;
      }
    }
    Shape** next = nullptr;
    try
    {
      next = new Shape*[size_ + 1];
    }
    catch (...)
    {
      if (newly_owned)
      {
        delete stored;
      }
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = shapes_[i];
    }
    next[index] = stored;
    for (std::size_t i = index; i < size_; ++i)
    {
      next[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = next;
    ++size_;
  }

  void FigureArray::insertMove(std::size_t index, FigureArray&& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (this == &other || other.empty())
    {
      return;
    }
    Shape** const next = new Shape*[size_ + other.size_];
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = shapes_[i];
    }
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      next[index + i] = other.shapes_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      next[other.size_ + i] = shapes_[i];
    }
    size_ += other.size_;
    delete[] shapes_;
    shapes_ = next;
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  void FigureArray::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    insertOne(index, shape.clone(), true);
  }

  void FigureArray::add(std::size_t index, Shape* shape)
  {
    insertOne(index, shape, false);
  }

  void FigureArray::add(std::size_t index, const FigureArray& other)
  {
    FigureArray copy(other);
    insertMove(index, std::move(copy));
  }

  void FigureArray::add(std::size_t index, FigureArray&& other)
  {
    insertMove(index, std::move(other));
  }

  FigureArray FigureArray::add(std::size_t index, const FigureArray& other) const
  {
    FigureArray copy(*this);
    copy.add(index, other);
    return copy;
  }

  FigureArray FigureArray::add(std::size_t index, FigureArray&& other) const
  {
    FigureArray copy(*this);
    if (this == &other)
    {
      copy.add(index, static_cast< const FigureArray& >(other));
    }
    else
    {
      copy.add(index, std::move(other));
    }
    return copy;
  }

  void FigureArray::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void FigureArray::append(Shape* shape)
  {
    add(size_, shape);
  }

  void FigureArray::append(const FigureArray& other)
  {
    add(size_, other);
  }

  void FigureArray::append(FigureArray&& other)
  {
    add(size_, std::move(other));
  }

  FigureArray FigureArray::append(const FigureArray& other) const
  {
    return add(size_, other);
  }

  FigureArray FigureArray::append(FigureArray&& other) const
  {
    return add(size_, std::move(other));
  }

  void FigureArray::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void FigureArray::preappend(Shape* shape)
  {
    add(0, shape);
  }

  void FigureArray::preappend(const FigureArray& other)
  {
    add(0, other);
  }

  void FigureArray::preappend(FigureArray&& other)
  {
    add(0, std::move(other));
  }

  FigureArray FigureArray::preappend(const FigureArray& other) const
  {
    return add(0, other);
  }

  FigureArray FigureArray::preappend(FigureArray&& other) const
  {
    return add(0, std::move(other));
  }

  void FigureArray::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid removal index");
    }
    Shape* const removed = shapes_[index];
    bool found = false;
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (i != index && shapes_[i] == removed)
      {
        found = true;
        break;
      }
    }
    if (!found)
    {
      delete removed;
    }
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    shapes_[size_ - 1] = nullptr;
    --size_;
    if (empty())
    {
      clear();
    }
  }

  void FigureArray::dropFirst()
  {
    remove(0);
  }

  void FigureArray::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Empty figure array");
    }
    remove(size_ - 1);
  }

  void FigureArray::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      Shape* const shape = shapes_[i];
      if (shape)
      {
        for (std::size_t j = i + 1; j < size_; ++j)
        {
          if (shapes_[j] == shape)
          {
            shapes_[j] = nullptr;
          }
        }
        delete shape;
      }
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  Shape* FigureArray::share(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
    return shapes_[index];
  }

  bool FigureArray::contains(const Shape* shape) const noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (shapes_[i] == shape)
      {
        return true;
      }
    }
    return false;
  }

  std::size_t FigureArray::mergeAtImpl(std::size_t index, FigureArray&& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (this == &other)
    {
      return merge();
    }
    if (other.empty())
    {
      return 0;
    }
    Shape** const next = new Shape*[size_ + other.size_];
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = shapes_[i];
    }
    std::size_t added = 0;
    std::size_t removed = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* const shape = other.shapes_[i];
      bool duplicate = contains(shape);
      for (std::size_t j = 0; j < i && !duplicate; ++j)
      {
        if (other.shapes_[j] == shape)
        {
          duplicate = true;
        }
      }
      if (duplicate)
      {
        ++removed;
      }
      else
      {
        next[index + added] = shape;
        ++added;
      }
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      next[i + added] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = next;
    size_ += added;
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    return removed;
  }

  std::size_t FigureArray::merge()
  {
    std::size_t removed = 0;
    std::size_t i = 0;
    while (i < size_)
    {
      bool duplicate = false;
      for (std::size_t j = 0; j < i; ++j)
      {
        if (shapes_[j] == shapes_[i])
        {
          duplicate = true;
          break;
        }
      }
      if (duplicate)
      {
        remove(i);
        ++removed;
      }
      else
      {
        ++i;
      }
    }
    return removed;
  }

  std::pair< FigureArray, std::size_t > FigureArray::merge() const
  {
    FigureArray copy(*this);
    const std::size_t removed = copy.merge();
    return {std::move(copy), removed};
  }

  std::size_t FigureArray::mergeAt(std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    return merge();
  }

  std::pair< FigureArray, std::size_t > FigureArray::mergeAt(std::size_t index) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    return merge();
  }

  std::size_t FigureArray::mergeAt(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (contains(&shape))
    {
      return 1;
    }
    FigureArray incoming;
    incoming.append(shape);
    return mergeAtImpl(index, std::move(incoming));
  }

  std::size_t FigureArray::mergeAt(std::size_t index, Shape* shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (!shape)
    {
      throw std::invalid_argument("Null shape");
    }
    if (contains(shape))
    {
      return 1;
    }
    FigureArray incoming;
    incoming.append(shape);
    return mergeAtImpl(index, std::move(incoming));
  }

  std::size_t FigureArray::mergeAt(std::size_t index, const FigureArray& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    FigureArray incoming;
    std::size_t removed = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      bool duplicate = contains(other.shapes_[i]);
      for (std::size_t j = 0; j < i && !duplicate; ++j)
      {
        if (other.shapes_[j] == other.shapes_[i])
        {
          duplicate = true;
        }
      }
      if (duplicate)
      {
        ++removed;
      }
      else
      {
        incoming.append(*other.shapes_[i]);
      }
    }
    insertMove(index, std::move(incoming));
    return removed;
  }

  std::size_t FigureArray::mergeAt(std::size_t index, FigureArray&& other)
  {
    return mergeAtImpl(index, std::move(other));
  }

  std::pair< FigureArray, std::size_t > FigureArray::mergeAt(std::size_t index, const FigureArray& other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    FigureArray incoming;
    std::size_t removed = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      bool duplicate = contains(other.shapes_[i]);
      for (std::size_t j = 0; j < i && !duplicate; ++j)
      {
        if (other.shapes_[j] == other.shapes_[i])
        {
          duplicate = true;
        }
      }
      if (duplicate)
      {
        ++removed;
      }
      else
      {
        incoming.append(*other.shapes_[i]);
      }
    }
    FigureArray copy(*this);
    copy.insertMove(index, std::move(incoming));
    return {std::move(copy), removed};
  }

  std::pair< FigureArray, std::size_t > FigureArray::mergeAt(std::size_t index, FigureArray&& other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (this == &other)
    {
      FigureArray copy(*this);
      return {std::move(copy), other.size_};
    }
    FigureArray copy(*this);
    const std::size_t removed = copy.mergeAt(index, std::move(other));
    return {std::move(copy), removed};
  }

  std::size_t FigureArray::merge(const Shape& shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t FigureArray::merge(Shape* shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t FigureArray::merge(const FigureArray& other)
  {
    return mergeAt(size_, other);
  }

  std::size_t FigureArray::merge(FigureArray&& other)
  {
    return mergeAt(size_, std::move(other));
  }

  std::pair< FigureArray, std::size_t > FigureArray::merge(const FigureArray& other) const
  {
    return mergeAt(size_, other);
  }

  std::pair< FigureArray, std::size_t > FigureArray::merge(FigureArray&& other) const
  {
    return mergeAt(size_, std::move(other));
  }

  std::size_t FigureArray::premerge()
  {
    return merge();
  }

  std::pair< FigureArray, std::size_t > FigureArray::premerge() const
  {
    return merge();
  }

  std::size_t FigureArray::premerge(const Shape& shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t FigureArray::premerge(Shape* shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t FigureArray::premerge(const FigureArray& other)
  {
    return mergeAt(0, other);
  }

  std::size_t FigureArray::premerge(FigureArray&& other)
  {
    return mergeAt(0, std::move(other));
  }

  std::pair< FigureArray, std::size_t > FigureArray::premerge(const FigureArray& other) const
  {
    return mergeAt(0, other);
  }

  std::pair< FigureArray, std::size_t > FigureArray::premerge(FigureArray&& other) const
  {
    return mergeAt(0, std::move(other));
  }
}
