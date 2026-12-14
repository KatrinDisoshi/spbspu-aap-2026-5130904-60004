#include <iostream>
#include <stdexcept>
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "composite_shape.hpp"

namespace
{
  void printComposite(const pelipenko::CompositeShape &composite, const char *title)
  {
    std::cout << title << '\n';
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      const pelipenko::Shape &shape = composite.get(i);
      const pelipenko::rectangle_t frame = shape.getFrameRect();
      std::cout << "Area: " << shape.getArea();
      std::cout << " | Frame: " << frame.width << "x" << frame.height;
      std::cout << " at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }
    std::cout << "Total Area: " << composite.getArea() << '\n';
    const pelipenko::rectangle_t total = composite.getFrameRect();
    std::cout << "Total Frame: " << total.width << "x" << total.height;
    std::cout << " at (" << total.pos.x << ", " << total.pos.y << ")\n";
  }

  void scaleAround(pelipenko::CompositeShape &composite, const pelipenko::point_t &p, double factor)
  {
    const pelipenko::point_t center = composite.getFrameRect().pos;
    composite.scale(factor);
    composite.move({p.x + ((center.x - p.x) * factor), p.y + ((center.y - p.y) * factor)});
  }
}

int main()
{
  constexpr double rect_width = 4.0;
  constexpr double rect_height = 2.0;
  constexpr int triangle_size = 3;
  constexpr int pentagon_sides = 5;
  constexpr double pentagon_side = 2.0;

  try
  {
    pelipenko::CompositeShape composite;
    composite.append(pelipenko::Rectangle(rect_width, rect_height, {0.0, 0.0}));

    const pelipenko::point_t triangle[triangle_size] = {{1.0, 1.0}, {5.0, 1.0}, {1.0, 4.0}};
    composite.append(pelipenko::Polygon(triangle, triangle_size));

    const pelipenko::point_t pentagon_center = {-2.0, -2.0};
    composite.preappend(pelipenko::Regular(pentagon_center, pentagon_sides, pentagon_side));

    printComposite(composite, "=== BEFORE ===");

    double cx = 0.0;
    double cy = 0.0;
    double factor = 0.0;
    if (!(std::cin >> cx >> cy >> factor))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }

    scaleAround(composite, {cx, cy}, factor);
    printComposite(composite, "=== AFTER ===");
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return 2;
  }

  return 0;
}
