
#include "complexquad.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>

using namespace dorofeev;

namespace {
  constexpr std::size_t shape_count = 3;
  constexpr double half = 2.0;

  constexpr double rectangle_width = 6.0;
  constexpr double rectangle_height = 4.0;
  constexpr double rectangle_center_x = 2.0;
  constexpr double rectangle_center_y = 3.0;

  constexpr double triangle_leg = 6.0;
  constexpr double quadrilateral_side = 4.0;

  rectangle_t getOverallFrame(Shape *const *shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();

    double min_x = first.pos.x - first.width / half;
    double max_x = first.pos.x + first.width / half;
    double min_y = first.pos.y - first.height / half;
    double max_y = first.pos.y + first.height / half;

    for (std::size_t i = 1; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();

      const double left = frame.pos.x - frame.width / half;
      const double right = frame.pos.x + frame.width / half;
      const double bottom = frame.pos.y - frame.height / half;
      const double top = frame.pos.y + frame.height / half;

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

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / half, (min_y + max_y) / half}};
  }

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "Width: " << frame.width << "\n";
    std::cout << "Height: " << frame.height << "\n";
    std::cout << "Center: (" << frame.pos.x << "," << frame.pos.y << ")\n";
  }

  void printReport(Shape *const *shapes, std::size_t count)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      total_area += area;

      std::cout << "Area: " << area << "\n";
      printFrame(shapes[i]->getFrameRect());
    }

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Overall frame:\n";
    printFrame(getOverallFrame(shapes, count));
  }

  void scaleAll(Shape **shapes, std::size_t count, const point_t &scale_point, double coefficient)
  {
    for (std::size_t i = 0; i < count; ++i) {
      const rectangle_t before = shapes[i]->getFrameRect();

      shapes[i]->move(scale_point);
      const rectangle_t after = shapes[i]->getFrameRect();

      const double dx = after.pos.x - before.pos.x;
      const double dy = after.pos.y - before.pos.y;

      shapes[i]->scale(coefficient);
      shapes[i]->move(-coefficient * dx, -coefficient * dy);
    }
  }
}

int main()
{
  int result = 0;

  try {
    Rectangle rectangle(rectangle_width, rectangle_height, point_t{rectangle_center_x, rectangle_center_y});

    Triangle triangle(point_t{0.0, 0.0}, point_t{triangle_leg, 0.0}, point_t{0.0, triangle_leg});

    Complexquad complexquad(point_t{0.0, 0.0}, point_t{quadrilateral_side, quadrilateral_side},
        point_t{quadrilateral_side, 0.0}, point_t{0.0, quadrilateral_side});

    Shape *shapes[shape_count] = {&rectangle, &triangle, &complexquad};

    std::cout << "Before scaling:\n";
    printReport(shapes, shape_count);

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

    scaleAll(shapes, shape_count, scale_point, coefficient);

    std::cout << "\nAfter scaling:\n";
    printReport(shapes, shape_count);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    result = 1;
  }

  return result;
}
