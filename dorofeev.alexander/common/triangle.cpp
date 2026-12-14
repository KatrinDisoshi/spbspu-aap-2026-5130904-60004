#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <stdexcept>

namespace dorofeev {
  namespace {
    const double half = 0.5;
  }

  Triangle::Triangle(const point_t & a, const point_t & b, const point_t & c):
    a_(a),
    b_(b),
    c_(c)
  {
    const double area = getArea();
    if (area == 0) {
      throw std::invalid_argument("Triangle cannot be degenerate");
    }
  }

  double Triangle::getArea() const
  {
    return half * std::abs(a_.x * (b_.y - c_.y) + b_.x * (c_.y - a_.y) + c_.x * (a_.y - b_.y));
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x});
    const double minY = std::min({a_.y, b_.y, c_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y});
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2, (minY + maxY) / 2}};
  }

  void Triangle::move(const point_t & point)
  {
    const double dx = point.x - (a_.x + b_.x + c_.x) / 3;
    const double dy = point.y - (a_.y + b_.y + c_.y) / 3;
    move(dx, dy);
  }

  void Triangle::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
  }

  void Triangle::scale(double coefficient)
  {
    if (coefficient <= 0) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    const double centerX = (a_.x + b_.x + c_.x) / 3;
    const double centerY = (a_.y + b_.y + c_.y) / 3;
    a_.x = centerX + (a_.x - centerX) * coefficient;
    a_.y = centerY + (a_.y - centerY) * coefficient;
    b_.x = centerX + (b_.x - centerX) * coefficient;
    b_.y = centerY + (b_.y - centerY) * coefficient;
    c_.x = centerX + (c_.x - centerX) * coefficient;
    c_.y = centerY + (c_.y - centerY) * coefficient;
  }

  Shape * Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
