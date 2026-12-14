#include "composite-shape.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>

namespace chervov
{
  void printFrame(const rectangle_t &frame)
  {
    std::cout << "width=" << frame.width << " height=" << frame.height << " pos=(" << frame.pos.x << ", " << frame.pos.y
              << ")\n";
  }

  void printShapes(const CompositeShape &shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.get(i);
      std::cout << "Shape " << i + 1 << "\nArea: " << shape.getArea() << "\nFrame: ";
      printFrame(shape.getFrameRect());
    }
    std::cout << "Total area: " << shapes.getArea() << "\nTotal frame: ";
    printFrame(shapes.getFrameRect());
  }
}

int main()
{
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const chervov::point_t rect_pos = {1.0, 1.0};

  const chervov::rectangle_t rect2_data{6.0, 4.0, {-2.0, -1.0}};

  const double outer_radius = 5.0;
  const double inner_radius = 2.0;
  const chervov::point_t outer_pos = {8.0, 3.0};
  const chervov::point_t inner_pos = {9.0, 3.0};

  const double radius_x = 3.0;
  const double radius_y = 1.5;
  const chervov::point_t ellipse_pos = {-4.0, 2.0};

  try
  {
    const chervov::Rectangle rectangle(rect_width, rect_height, rect_pos);
    const chervov::Rubber rubber(inner_radius, inner_pos, outer_radius, outer_pos);
    const chervov::Ellipse ellipse(radius_x, radius_y, ellipse_pos);
    const chervov::Rectangle rectangle2(rect2_data);

    chervov::CompositeShape shapes;
    shapes.append(ellipse);
    shapes.preappend(rectangle);
    shapes.add(1, rubber);
    shapes.append(rectangle2);

    std::cout << "Before scaling:\n";
    chervov::printShapes(shapes);
    std::cout << "Enter x, y and scale factor:\n";
    chervov::point_t point{};
    double factor = 0.0;
    if (!(std::cin >> point.x >> point.y >> factor))
    {
      std::cerr << "Invalid x, y or factor scale\n";
      return 1;
    }
    shapes.scale(point, factor);
    std::cout << "After scaling:\n";
    chervov::printShapes(shapes);
  }
  catch (const std::exception &error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
