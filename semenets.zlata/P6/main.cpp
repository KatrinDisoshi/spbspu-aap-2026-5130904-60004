#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"
#include <cstddef>
#include <exception>
#include <iostream>

namespace semenets {
  void printFrame(const rectangle_t &frame)
  {
    std::cout << "width=" << frame.width << " height=" << frame.height << " pos=(" << frame.pos.x << ", " << frame.pos.y
              << ")\n";
  }

  void printShapes(const CompositeShape &shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i) {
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
  const semenets::point_t rect_pos = {0.0, 0.0};

  const semenets::point_t ellipse_pos = {6.0, 3.0};
  const double ellipse_rx = 2.0;
  const double ellipse_ry = 1.0;

  const semenets::point_t ellipse2_pos = {-4.0, 2.0};
  const double ellipse2_rx = 1.0;
  const double ellipse2_ry = 1.5;

  const semenets::point_t tri_a = {0.0, 5.0};
  const semenets::point_t tri_b = {4.0, 5.0};
  const semenets::point_t tri_c = {0.0, 8.0};

  try {
    const semenets::Rectangle rectangle(rect_width, rect_height, rect_pos);
    const semenets::Ellipse ellipse(ellipse_pos, ellipse_rx, ellipse_ry);
    const semenets::Ellipse ellipse2(ellipse2_pos, ellipse2_rx, ellipse2_ry);
    const semenets::Triangle triangle(tri_a, tri_b, tri_c);

    semenets::CompositeShape shapes;
    shapes.append(rectangle);
    shapes.append(ellipse);
    shapes.preappend(triangle);
    shapes.add(1, ellipse2);

    std::cout << "Before scaling:\n";
    semenets::printShapes(shapes);

    std::cout << "Enter x, y and scale factor:\n";
    semenets::point_t point{};
    double factor = 0.0;
    if (!(std::cin >> point.x >> point.y >> factor)) {
      std::cerr << "Invalid x, y or scale factor\n";
      return 1;
    }

    shapes.scale(point, factor);
    std::cout << "After scaling:\n";
    semenets::printShapes(shapes);
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
