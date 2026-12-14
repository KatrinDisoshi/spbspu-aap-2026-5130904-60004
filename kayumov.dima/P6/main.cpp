#include "../common/base-types.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace
{
  const double HALF = 2.0;

  void scaleShapeAroundPoint(kayumov::Shape& shape, const kayumov::point_t& center, double factor)
  {
    const kayumov::point_t initial_pos = shape.getFrameRect().pos;
    shape.move(center);
    const kayumov::point_t after_move_pos = shape.getFrameRect().pos;

    const double dx = (initial_pos.x - after_move_pos.x) * factor;
    const double dy = (initial_pos.y - after_move_pos.y) * factor;

    shape.scale(factor);
    shape.move(dx, dy);
  }

  void scaleAll(kayumov::CompositeShape& composite, const kayumov::point_t& center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (size_t i = 0; i < composite.size(); ++i)
    {
      scaleShapeAroundPoint(composite.at(i), center, factor);
    }
  }

  double getTotalArea(const kayumov::CompositeShape& composite)
  {
    double total = 0.0;
    for (size_t i = 0; i < composite.size(); ++i)
    {
      total += composite.at(i).getArea();
    }
    return total;
  }

  kayumov::rectangle_t getTotalFrameRect(const kayumov::CompositeShape& composite)
  {
    if (composite.empty())
    {
      throw std::logic_error("Cannot compute frame rect of empty composite shape");
    }

    const kayumov::rectangle_t first_rect = composite.first().getFrameRect();
    double min_x = first_rect.pos.x - (first_rect.width / HALF);
    double max_x = first_rect.pos.x + (first_rect.width / HALF);
    double min_y = first_rect.pos.y - (first_rect.height / HALF);
    double max_y = first_rect.pos.y + (first_rect.height / HALF);

    for (size_t i = 1; i < composite.size(); ++i)
    {
      const kayumov::rectangle_t rect = composite.at(i).getFrameRect();
      min_x = std::min(min_x, rect.pos.x - (rect.width / HALF));
      max_x = std::max(max_x, rect.pos.x + (rect.width / HALF));
      min_y = std::min(min_y, rect.pos.y - (rect.height / HALF));
      max_y = std::max(max_y, rect.pos.y + (rect.height / HALF));
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const kayumov::point_t pos = {min_x + (width / HALF), min_y + (height / HALF)};
    return {width, height, pos};
  }

  void printRect(std::ostream& out, const kayumov::rectangle_t& rect)
  {
    out << "width=" << rect.width << ", height=" << rect.height;
    out << ", center=(" << rect.pos.x << ", " << rect.pos.y << ")";
  }

  void printCompositeInfo(std::ostream& out, const kayumov::CompositeShape& composite)
  {
    for (size_t i = 0; i < composite.size(); ++i)
    {
      const kayumov::Shape& shape = composite.at(i);
      out << "Shape " << i << ": area=" << shape.getArea() << ", frame=[";
      printRect(out, shape.getFrameRect());
      out << "]\n";
    }
    out << "Total area: " << getTotalArea(composite) << "\n";
    if (!composite.empty())
    {
      out << "Total frame: [";
      printRect(out, getTotalFrameRect(composite));
      out << "]\n";
    }
  }
}

int main()
{
  try
  {
    kayumov::CompositeShape composite;
    const double rect_w = 4.0;
    const double rect_h = 2.0;
    const double rect_x = 1.0;
    const double rect_y = 1.0;
    composite.append(kayumov::Rectangle(rect_w, rect_h, {rect_x, rect_y}));
    const double ell_rx = 3.0;
    const double ell_ry = 1.5;
    const double ell_x = -2.0;
    const double ell_y = 4.0;
    composite.preappend(kayumov::Ellipse(ell_rx, ell_ry, {ell_x, ell_y}));
    const double tri_x2 = 4.0;
    const double tri_y3 = 3.0;
    composite.add(1, kayumov::Triangle({0.0, 0.0}, {tri_x2, 0.0}, {0.0, tri_y3}));

    std::cout << "Before scaling:\n";
    printCompositeInfo(std::cout, composite);

    kayumov::point_t scale_center = {0.0, 0.0};
    double factor = 1.0;
    if (!(std::cin >> scale_center.x >> scale_center.y >> factor))
    {
      std::cerr << "Error: invalid input parameters\n";
      return 1;
    }

    scaleAll(composite, scale_center, factor);

    std::cout << "\nAfter scaling:\n";
    printCompositeInfo(std::cout, composite);
  }
  catch (const std::exception& err)
  {
    std::cerr << "Error: " << err.what() << "\n";
    return 2;
  }

  return 0;
}
