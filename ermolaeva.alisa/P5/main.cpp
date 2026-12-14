#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "circle.hpp"
#include "diamond.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace ermolaeva
{
  void isoScale(Shape * const * shapes, size_t size, point_t p, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    for (size_t i = 0; i < size; ++i)
    {
      const point_t c = shapes[i]->getFrameRect().pos;
      shapes[i]->move(p);
      shapes[i]->move((c.x - p.x) * k, (c.y - p.y) * k);
      shapes[i]->scale(k);
    }
  }

  rectangle_t getTotalFrame(Shape * const * shapes, size_t size)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double left = frame.pos.x - frame.width / 2;
    double right = frame.pos.x + frame.width / 2;
    double bottom = frame.pos.y - frame.height / 2;
    double top = frame.pos.y + frame.height / 2;
    for (size_t i = 1; i < size; ++i)
    {
      frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }
    const point_t pos = {(left + right) / 2, (bottom + top) / 2};
    return {right - left, top - bottom, pos};
  }

  void printFrame(const rectangle_t & r)
  {
    std::cout << "width=" << r.width << " height=" << r.height;
    std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
  }

  void printInfo(Shape * const * shapes, size_t size)
  {
    double total = 0.0;
    for (size_t i = 0; i < size; ++i)
    {
      const double area = shapes[i]->getArea();
      total += area;
      std::cout << "shape " << i + 1 << ": area=" << area << "; frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "total area=" << total << "\n";
    std::cout << "total frame: ";
    printFrame(getTotalFrame(shapes, size));
  }

  void freeShapes(Shape * const * shapes, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  using namespace ermolaeva;
  constexpr size_t size = 4;
  const point_t rect_pos = {1.0, 2.0};
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const point_t tall_pos = {-2.0, 1.0};
  const double tall_width = 2.0;
  const double tall_height = 4.0;
  const point_t circle_pos = {5.0, 5.0};
  const double circle_radius = 1.5;
  const point_t diamond_pos = {0.0, -4.0};
  const double diamond_hor = 6.0;
  const double diamond_ver = 3.0;
  Shape * shapes[size] = {nullptr, nullptr, nullptr, nullptr};
  try
  {
    shapes[0] = new Rectangle(rect_pos, rect_width, rect_height);
    shapes[1] = new Rectangle(tall_pos, tall_width, tall_height);
    shapes[2] = new Circle(circle_pos, circle_radius);
    shapes[3] = new Diamond(diamond_pos, diamond_hor, diamond_ver);
  }
  catch (const std::exception & e)
  {
    std::cerr << "error: " << e.what() << "\n";
    freeShapes(shapes, size);
    return 1;
  }

  std::cout << "before scaling:\n";
  printInfo(shapes, size);
  point_t p = {0.0, 0.0};
  double k = 0.0;
  std::cin >> p.x >> p.y >> k;
  if (!std::cin)
  {
    std::cerr << "error: invalid input\n";
    freeShapes(shapes, size);
    return 1;
  }
  try
  {
    isoScale(shapes, size, p, k);
    std::cout << "after scaling:\n";
    printInfo(shapes, size);
  }
  catch (const std::exception & e)
  {
    std::cerr << "error: " << e.what() << "\n";
    freeShapes(shapes, size);
    return 1;
  }
  freeShapes(shapes, size);
  return 0;
}
