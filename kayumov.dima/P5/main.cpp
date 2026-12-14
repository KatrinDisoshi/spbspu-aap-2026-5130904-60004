#include <iostream>
#include <algorithm>
#include <stdexcept>
#include "rectangle.hpp"
#include "ellipse.hpp"
#include "triangle.hpp"

namespace kayumov
{
  rectangle_t getTotalFrame(const Shape* const* shapes, size_t count)
  {
    if (count == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first = shapes[0]->getFrameRect();
    constexpr double HALF = 0.5;
    double min_x = first.pos.x - first.width * HALF;
    double max_x = first.pos.x + first.width * HALF;
    double min_y = first.pos.y - first.height * HALF;
    double max_y = first.pos.y + first.height * HALF;

    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      min_x = std::min(min_x, r.pos.x - r.width * HALF);
      max_x = std::max(max_x, r.pos.x + r.width * HALF);
      min_y = std::min(min_y, r.pos.y - r.height * HALF);
      max_y = std::max(max_y, r.pos.y + r.height * HALF);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * HALF, (min_y + max_y) * HALF}};
  }

  void scaleAroundPoint(Shape* const* shapes, size_t count, const point_t& center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    for (size_t i = 0; i < count; ++i)
    {
      const point_t init_pos = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      const point_t moved_pos = shapes[i]->getFrameRect().pos;
      const double dx = (init_pos.x - moved_pos.x) * factor;
      const double dy = (init_pos.y - moved_pos.y) * factor;
      shapes[i]->scale(factor);
      shapes[i]->move(dx, dy);
    }
  }

  void printShapesInfo(std::ostream& out, const Shape* const* shapes, size_t count)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;

      out << "Shape #" << (i + 1) << ": area = " << area << ", frame = [w: " << frame.width << ", h: " << frame.height
          << ", pos: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
    }

    const rectangle_t total_frame = getTotalFrame(shapes, count);
    out << "Total area = " << total_area << "\n"
        << "Total frame = [w: " << total_frame.width << ", h: " << total_frame.height << ", pos: (" << total_frame.pos.x
        << ", " << total_frame.pos.y << ")]\n";
  }
}

int main()
{
  using namespace kayumov;

  try
  {
    constexpr double R1_W = 4.0;
    constexpr double R1_H = 2.0;
    constexpr double R2_X1 = -2.0;
    constexpr double R2_Y1 = -3.0;
    constexpr double EL_RX = 3.0;
    constexpr double EL_RY = 1.5;
    constexpr double EL_X = 2.0;
    constexpr double EL_Y = -1.0;
    constexpr double TR_X2 = 3.0;
    constexpr double TR_Y3 = 4.0;
    constexpr double SC_X = 8.0;
    constexpr double SC_Y = 6.0;
    constexpr double DEF_FACTOR = 1.5;

    Rectangle rect1(R1_W, R1_H, {1.0, 1.0});
    Rectangle rect2({R2_X1, R2_Y1}, {0.0, 1.0});
    Ellipse ellipse(EL_RX, EL_RY, {EL_X, EL_Y});
    Triangle triangle({0.0, 0.0}, {TR_X2, 0.0}, {0.0, TR_Y3});

    Shape* shapes[] = {&rect1, &rect2, &ellipse, &triangle};
    constexpr size_t shapes_count = 4;

    std::cout << "--- Initial state ---\n";
    printShapesInfo(std::cout, shapes, shapes_count);

    point_t scale_center{SC_X, SC_Y};
    double scale_factor = DEF_FACTOR;

    if (!(std::cin >> scale_center.x >> scale_center.y))
    {
      std::cerr << "Error: invalid input format\n";
      return 1;
    }

    if (!(std::cin >> scale_factor))
    {
      std::cerr << "Error: invalid input format\n";
      return 1;
    }

    if (scale_factor <= 0.0)
    {
      std::cerr << "Error: scale factor must be positive\n";
      return 1;
    }

    scaleAroundPoint(shapes, shapes_count, scale_center, scale_factor);

    std::cout << "\n--- After scaling ---\n";
    printShapesInfo(std::cout, shapes, shapes_count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
