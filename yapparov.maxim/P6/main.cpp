#include "CompositeShape.hpp"
#include "../common/complexquad.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace yapparov
{
  const double two = 2.0;
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const int poly_size = 5;

  void scaleShapes(CompositeShape& shapes, const point_t& p, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("invalid scale factor");
    }
    for (int i = 0; i < shapes.size(); ++i)
    {
      Shape& shape = shapes.at(i);
      const point_t old = shape.getFrameRect().pos;
      shape.move(p);
      const point_t now = shape.getFrameRect().pos;
      shape.scale(k);
      shape.move((old.x - now.x) * k, (old.y - now.y) * k);
    }
  }

  rectangle_t totalFrame(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::logic_error("cannot calculate frame of empty CompositeShape");
    }
    const rectangle_t first = shapes.first().getFrameRect();
    double min_x = first.pos.x - first.width / two;
    double max_x = first.pos.x + first.width / two;
    double min_y = first.pos.y - first.height / two;
    double max_y = first.pos.y + first.height / two;

    for (int i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t r = shapes.at(i).getFrameRect();
      min_x = std::min(min_x, r.pos.x - r.width / two);
      max_x = std::max(max_x, r.pos.x + r.width / two);
      min_y = std::min(min_y, r.pos.y - r.height / two);
      max_y = std::max(max_y, r.pos.y + r.height / two);
    }
    rectangle_t result;
    result.width = max_x - min_x;
    result.height = max_y - min_y;
    result.pos = {(min_x + max_x) / two, (min_y + max_y) / two};
    return result;
  }

  void printFrame(const rectangle_t& r)
  {
    std::cout << "width = " << r.width << ", height = " << r.height << ", center = (" << r.pos.x << ", " << r.pos.y
              << ")\n";
  }

  void showInfo(const CompositeShape& shapes)
  {
    double total_area = 0.0;
    for (int i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.at(i);
      const double area = shape.getArea();
      total_area += area;
      std::cout << "Shape " << i + 1 << ": area = " << area << ", ";
      printFrame(shape.getFrameRect());
    }
    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total frame: ";
    printFrame(totalFrame(shapes));
  }
}

int main()
{
  using namespace yapparov;
  const point_t rect_pos = {0.0, 0.0};
  const point_t quad_a = {1.0, 1.0};
  const point_t quad_b = {5.0, 5.0};
  const point_t quad_c = {5.0, 1.0};
  const point_t quad_d = {1.0, 5.0};
  const point_t poly[5] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 3.0}, {2.0, 5.0}, {0.0, 3.0}};
  try
  {
    const Rectangle rectangle(rect_width, rect_height, rect_pos);
    const Complexquad complexquad(quad_a, quad_b, quad_c, quad_d);
    const Polygon polygon(poly, poly_size);
    CompositeShape shapes;
    shapes.append(rectangle);
    shapes.append(complexquad);
    shapes.append(polygon);
    std::cout << "Before:\n";
    showInfo(shapes);
    point_t center;
    double factor = 0.0;
    if (!(std::cin >> center.x >> center.y >> factor))
    {
      throw std::invalid_argument("invalid input");
    }
    scaleShapes(shapes, center, factor);

    std::cout << "\nAfter:\n";
    showInfo(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
