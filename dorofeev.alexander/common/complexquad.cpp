#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <stdexcept>

namespace dorofeev {
  namespace {
    const double half = 0.5;
    const double epsilon = 1e-10;

    double cross(const point_t &v, const point_t &w)
    {
      return v.x * w.y - v.y * w.x;
    }

    bool crossAt(const point_t &p1, const point_t &p2, const point_t &p3, const point_t &p4, point_t &res)
    {
      const point_t r = {p2.x - p1.x, p2.y - p1.y};
      const point_t s = {p4.x - p3.x, p4.y - p3.y};
      const point_t q = {p3.x - p1.x, p3.y - p1.y};
      const double denominator = cross(r, s);

      if (std::abs(denominator) < epsilon) {
        return false;
      }

      const double t = cross(q, s) / denominator;
      const double u = cross(q, r) / denominator;

      if (t < 0.0 || t > 1.0 || u < 0.0 || u > 1.0) {
        return false;
      }

      res = {p1.x + t * r.x, p1.y + t * r.y};
      return true;
    }

    double triangleArea(const point_t &a, const point_t &b, const point_t &c)
    {
      const point_t ab = {b.x - a.x, b.y - a.y};
      const point_t ac = {c.x - a.x, c.y - a.y};
      return half * std::abs(cross(ab, ac));
    }

    point_t getCenter(const point_t &a, const point_t &b, const point_t &c, const point_t &d)
    {
      point_t p = {0.0, 0.0};

      if (crossAt(a, b, c, d, p) || crossAt(b, c, d, a, p)) {
        return p;
      }
      throw std::invalid_argument("Complexquad must have self-intersection");
    }

    double getLobesArea(const point_t &a, const point_t &b, const point_t &c, const point_t &d)
    {
      point_t p = {0.0, 0.0};

      if (crossAt(a, b, c, d, p)) {
        return triangleArea(p, b, c) + triangleArea(p, d, a);
      }

      if (crossAt(b, c, d, a, p)) {
        return triangleArea(p, a, b) + triangleArea(p, c, d);
      }
      throw std::invalid_argument("Complexquad must have self-intersection");
    }

    void scalePoint(point_t &p, const point_t &center, double coefficient)
    {
      p.x = center.x + (p.x - center.x) * coefficient;
      p.y = center.y + (p.y - center.y) * coefficient;
    }
  }

  Complexquad::Complexquad(const point_t &a, const point_t &b, const point_t &c, const point_t &d):
    a_(a),
    b_(b),
    c_(c),
    d_(d)
  {
    getCenter(a_, b_, c_, d_);
  }

  double Complexquad::getArea() const
  {
    return getLobesArea(a_, b_, c_, d_);
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x, d_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x, d_.x});
    const double minY = std::min({a_.y, b_.y, c_.y, d_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y, d_.y});
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2, (minY + maxY) / 2}};
  }

  void Complexquad::move(const point_t &point)
  {
    const point_t center = getCenter(a_, b_, c_, d_);
    move(point.x - center.x, point.y - center.y);
  }

  void Complexquad::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
    d_.x += dx;
    d_.y += dy;
  }

  void Complexquad::scale(double coefficient)
  {
    if (coefficient <= 0) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    const point_t center = getCenter(a_, b_, c_, d_);
    scalePoint(a_, center, coefficient);
    scalePoint(b_, center, coefficient);
    scalePoint(c_, center, coefficient);
    scalePoint(d_, center, coefficient);
  }

  Shape *Complexquad::clone() const
  {
    return new Complexquad(*this);
  }
}
