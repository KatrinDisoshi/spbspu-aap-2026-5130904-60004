#include "../common/complexquad.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>

using namespace dorofeev;

namespace {
  constexpr double divisor = 2.0;

  constexpr double rectangle_width = 6.0;
  constexpr double rectangle_height = 4.0;
  constexpr double rectangle_center_x = 2.0;
  constexpr double rectangle_center_y = 3.0;

  constexpr double triangle_leg = 6.0;
  constexpr double quadrilateral_side = 4.0;

  rectangle_t getOverallFrame(const CompositeShape & shapes)
  {
    const rectangle_t first = shapes.first().getFrameRect();

    double min_x = first.pos.x - first.width / divisor;
    double max_x = first.pos.x + first.width / divisor;
    double min_y = first.pos.y - first.height / divisor;
    double max_y = first.pos.y + first.height / divisor;

    for (std::size_t i = 1; i < shapes.size(); ++i) {
      const rectangle_t frame = shapes.at(i).getFrameRect();

      const double left = frame.pos.x - frame.width / divisor;
      const double right = frame.pos.x + frame.width / divisor;
      const double bottom = frame.pos.y - frame.height / divisor;
      const double top = frame.pos.y + frame.height / divisor;

      if (left < min_x) {
        min_x = left;
      }
      if (right > max_x) {
        max_x = right;
      }
      if (bottom < min_y) {
        min_y = bottom;
      }
      if (top > max_y) {
        max_y = top;
      }
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / divisor, (min_y + max_y) / divisor}};
  }

  void printFrame(const rectangle_t & frame)
  {
    std::cout << "Width: " << frame.width << "\n";
    std::cout << "Height: " << frame.height << "\n";
    std::cout << "Center: (" << frame.pos.x << "," << frame.pos.y << ")\n";
  }

  void printReport(const CompositeShape & shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const double area = shapes.at(i).getArea();
      total_area += area;

      std::cout << "Area: " << area << "\n";
      printFrame(shapes.at(i).getFrameRect());
    }

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Overall frame:\n";
    printFrame(getOverallFrame(shapes));
  }

  void scaleAll(CompositeShape & shapes, const point_t & scale_point, double coefficient)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      Shape & shape = shapes.at(i);
      const rectangle_t before = shape.getFrameRect();

      shape.move(scale_point);

      const rectangle_t after = shape.getFrameRect();

      const double dx = after.pos.x - before.pos.x;
      const double dy = after.pos.y - before.pos.y;

      shape.scale(coefficient);
      shape.move(-coefficient * dx, -coefficient * dy);
    }
  }
}

int main()
{
  CompositeShape shapes;
  int result = 0;

  try {
    shapes.append(Rectangle(rectangle_width, rectangle_height, point_t{rectangle_center_x, rectangle_center_y}));
    shapes.append(Triangle(point_t{0.0, 0.0}, point_t{triangle_leg, 0.0}, point_t{0.0, triangle_leg}));
    shapes.append(Complexquad(point_t{0.0, 0.0}, point_t{quadrilateral_side, quadrilateral_side},
        point_t{quadrilateral_side, 0.0}, point_t{0.0, quadrilateral_side}));

    std::cout << "Before scaling:\n";
    printReport(shapes);

    point_t scale_point = {0.0, 0.0};

    std::cout << "Enter scaling point (x y): ";
    if (!(std::cin >> scale_point.x >> scale_point.y)) {
      throw std::invalid_argument("Invalid point");
    }

    double coefficient = 0.0;

    std::cout << "Enter scale coefficient: ";
    if (!(std::cin >> coefficient) || coefficient <= 0.0) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    scaleAll(shapes, scale_point, coefficient);

    std::cout << "\nAfter scaling:\n";
    printReport(shapes);
  } catch (const std::exception & e) {
    std::cerr << "Error: " << e.what() << "\n";
    result = 1;
  }

  return result;
}
