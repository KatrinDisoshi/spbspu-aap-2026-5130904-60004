#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "diamond.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"

namespace ryabchikov
{
  void printFrame(const rectangle_t &frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << "\n";
  }

  void printShapes(Shape *const *shapes, size_t count)
  {
    double total_area = 0;
    double left = 0;
    double right = 0;
    double bottom = 0;
    double top = 0;

    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      std::cout << "Shape " << i + 1 << ": area " << area << ", frame: ";
      printFrame(frame);
      total_area += area;

      const double frame_left = frame.pos.x - frame.width / 2;
      const double frame_right = frame.pos.x + frame.width / 2;
      const double frame_bottom = frame.pos.y - frame.height / 2;
      const double frame_top = frame.pos.y + frame.height / 2;
      if (i == 0 || frame_left < left)
      {
        left = frame_left;
      }
      if (i == 0 || frame_right > right)
      {
        right = frame_right;
      }
      if (i == 0 || frame_bottom < bottom)
      {
        bottom = frame_bottom;
      }
      if (i == 0 || frame_top > top)
      {
        top = frame_top;
      }
    }

    std::cout << "Total area: " << total_area << "\n";
    const rectangle_t all{right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
    std::cout << "Frame of all shapes: ";
    printFrame(all);
  }

  void scaleAll(Shape *const *shapes, size_t count, point_t point, double k)
  {
    for (size_t i = 0; i < count; ++i)
    {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(point);
      const point_t after = shapes[i]->getFrameRect().pos;
      const double dx = (after.x - before.x) * k;
      const double dy = (after.y - before.y) * k;
      shapes[i]->scale(k);
      shapes[i]->move(-dx, -dy);
    }
  }
}

int main()
{
  using namespace ryabchikov;

  try
  {
    Rectangle rectangle({0, 0}, {4, 2});
    Xquare xquare({-3, 3}, 2);
    Diamond diamond({2, -3}, 4, 2);

    const size_t count = 3;
    Shape *shapes[count] = {&rectangle, &xquare, &diamond};

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Before scaling:\n";
    printShapes(shapes, count);

    std::cout << "Enter point x, y and coefficient k:\n";
    point_t point{0, 0};
    double k = 0;
    if (!(std::cin >> point.x >> point.y >> k))
    {
      throw std::invalid_argument("wrong input: expected three numbers");
    }
    if (k <= 0)
    {
      throw std::invalid_argument("scale coefficient must be positive");
    }

    scaleAll(shapes, count, point, k);
    std::cout << "After scaling:\n";
    printShapes(shapes, count);
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
