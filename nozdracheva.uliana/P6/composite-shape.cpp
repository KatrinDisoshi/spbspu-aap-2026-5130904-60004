#include "composite-shape.hpp"
#include <cmath>
#include <stdexcept>

namespace nozdracheva
{
  void CompositeShape::add(std::size_t index, const CompositeShape& shape)
  {
    FigureArray::add(index, static_cast< const Shape& >(shape));
  }

  void CompositeShape::append(const CompositeShape& shape)
  {
    FigureArray::append(static_cast< const Shape& >(shape));
  }

  void CompositeShape::preappend(const CompositeShape& shape)
  {
    FigureArray::preappend(static_cast< const Shape& >(shape));
  }

  double CompositeShape::getArea() const
  {
    double total_area = 0;
    for (std::size_t i = 0; i < size(); ++i)
    {
      total_area += at(i).getArea();
    }
    return total_area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("Empty composite shape has no frame");
    }
    rectangle_t rect = first().getFrameRect();
    double left = rect.pos.x - rect.width / 2;
    double right = rect.pos.x + rect.width / 2;
    double bottom = rect.pos.y - rect.height / 2;
    double top = rect.pos.y + rect.height / 2;
    for (std::size_t i = 1; i < size(); ++i)
    {
      rect = at(i).getFrameRect();
      const double x1 = rect.pos.x - rect.width / 2;
      const double x2 = rect.pos.x + rect.width / 2;
      const double y1 = rect.pos.y - rect.height / 2;
      const double y2 = rect.pos.y + rect.height / 2;
      if (x1 < left)
      {
        left = x1;
      }
      if (x2 > right)
      {
        right = x2;
      }
      if (y1 < bottom)
      {
        bottom = y1;
      }
      if (y2 > top)
      {
        top = y2;
      }
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void CompositeShape::move(const point_t& point)
  {
    const rectangle_t rect = getFrameRect();
    move(point.x - rect.pos.x, point.y - rect.pos.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Invalid displacement");
    }
    for (std::size_t i = 0; i < size(); ++i)
    {
      bool already_moved = false;
      for (std::size_t j = 0; j < i; ++j)
      {
        if (share(j) == share(i))
        {
          already_moved = true;
          break;
        }
      }
      if (!already_moved)
      {
        at(i).move(dx, dy);
      }
    }
  }

  void CompositeShape::scale(double k)
  {
    if (!std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Invalid scale");
    }
    if (empty())
    {
      return;
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size(); ++i)
    {
      bool already_scaled = false;
      for (std::size_t j = 0; j < i; ++j)
      {
        if (share(j) == share(i))
        {
          already_scaled = true;
          break;
        }
      }
      if (already_scaled)
      {
        continue;
      }
      Shape& shape = at(i);
      const point_t old_center = shape.getFrameRect().pos;
      const point_t new_center = {center.x + (old_center.x - center.x) * k, center.y + (old_center.y - center.y) * k};
      shape.scale(k);
      const point_t current_center = shape.getFrameRect().pos;
      shape.move(new_center.x - current_center.x, new_center.y - current_center.y);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
}
