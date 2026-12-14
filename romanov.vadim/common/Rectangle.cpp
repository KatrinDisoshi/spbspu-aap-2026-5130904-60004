#include "Rectangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include "../common/constants.hpp"
namespace romanov
{
  bool isSamePoint(const point_t& a, const point_t& b)
  {
    const double meas_err = kEpsilon;
    return (std::abs(a.getX() - b.getX()) < meas_err) && (std::abs(a.getY() - b.getY()) < meas_err);
  }
  Rectangle::Rectangle(point_t a, point_t b, point_t c, point_t d):
    width_(0.0),
    height_(0.0),
    pos_(0.0, 0.0)
  {
    const point_t pts[kNumPoints] = {a, b, c, d};
    for (int i = 0; i < kNumPoints; ++i)
    {
      for (int j = i + 1; j < kNumPoints; ++j)
      {
        if (isSamePoint(pts[i], pts[j]))
        {
          throw std::invalid_argument("Not an rectangle");
        }
      }
    }
    const double min_x = std::min({a.getX(), b.getX(), c.getX(), d.getX()});
    const double min_y = std::min({a.getY(), b.getY(), c.getY(), d.getY()});
    const double max_x = std::max({a.getX(), b.getX(), c.getX(), d.getX()});
    const double max_y = std::max({a.getY(), b.getY(), c.getY(), d.getY()});
    width_ = max_x - min_x;
    height_ = max_y - min_y;
    const double meas_err = kEpsilon;
    if (width_ <= meas_err || height_ <= meas_err)
    {
      throw std::invalid_argument("Not an rectangle");
    }
    for (int i = 0; i < kNumPoints; ++i)
    {
      const bool valid_x = (std::abs(pts[i].getX() - min_x) < meas_err) || (std::abs(pts[i].getX() - max_x) < meas_err);
      const bool valid_y = (std::abs(pts[i].getY() - min_y) < meas_err) || (std::abs(pts[i].getY() - max_y) < meas_err);
      if (!valid_x || !valid_y)
      {
        throw std::invalid_argument("Sides must be parallel to coordinate axes");
      }
    }
    pos_.setX((min_x + max_x) / kTwo);
    pos_.setY((min_y + max_y) / kTwo);
  }
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("width and height must be positive");
    }
  }
  double Rectangle::getArea() const
  {
    return width_ * height_;
  }
  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t(width_, height_, pos_);
  }
  void Rectangle::move(double dx, double dy)
  {
    pos_.setX(pos_.getX() + dx);
    pos_.setY(pos_.getY() + dy);
  }
  void Rectangle::move(const point_t& new_center)
  {
    const double dx = (new_center.getX() - pos_.getX());
    const double dy = (new_center.getY() - pos_.getY());
    move(dx, dy);
  }
  void Rectangle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("coefficent cant be negative");
    }
    width_ *= k;
    height_ *= k;
  }
  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

}
