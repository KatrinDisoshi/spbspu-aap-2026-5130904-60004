#include "composite-shape.hpp"
#include "ellipse.hpp"
#include "rectangle.hpp"
#include "rubber.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace
{
  void printRect(const nozdracheva::rectangle_t& rect)
  {
    std::cout << "center: (" << rect.pos.x << ", " << rect.pos.y << ")"
              << ", width: " << rect.width << ", height: " << rect.height << "\n";
  }

  void printShapes(const nozdracheva::CompositeShape& shapes)
  {
    std::cout << "Figures: " << shapes.size() << "\n";
    double total_area = 0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const nozdracheva::Shape& figure = shapes.at(i);
      std::cout << "Shape " << i + 1 << ":\n";
      const double area = figure.getArea();
      std::cout << "Area: " << area << "\nFrame: ";
      printRect(figure.getFrameRect());
      total_area += area;
    }
    std::cout << "Total area: " << total_area << "\nTotal frame: ";
    printRect(shapes.getFrameRect());
  }
}

int main()
{
  try
  {
    const nozdracheva::Rectangle rectangle(4, 2, {1, 1});
    const nozdracheva::Ellipse ellipse(3, 2, {-4, 2});
    const double outer_x = 8;
    const double inner_x = 8.5;
    const double center_y = 5;
    const nozdracheva::Rubber rubber(4, 1, {outer_x, center_y}, {inner_x, center_y});

    nozdracheva::CompositeShape inner;
    inner.append(rectangle);
    inner.append(ellipse);

    nozdracheva::CompositeShape middle;
    middle.append(inner);
    middle.append(rubber);

    nozdracheva::CompositeShape shapes;
    shapes.append(rectangle);
    shapes.append(ellipse);
    shapes.append(rubber);
    shapes.append(middle);

    std::cout << "Before scaling:\n";
    printShapes(shapes);

    nozdracheva::point_t point = {};
    double k = 0;
    std::cout << "Enter x, y and scale factor: ";
    if (!(std::cin >> point.x >> point.y >> k) || !std::isfinite(point.x) || !std::isfinite(point.y)
        || !std::isfinite(k) || k <= 0)
    {
      throw std::invalid_argument("Invalid input");
    }

    const nozdracheva::point_t old_center = shapes.getFrameRect().pos;
    shapes.scale(k);
    const nozdracheva::point_t new_center
        = {point.x + (old_center.x - point.x) * k, point.y + (old_center.y - point.y) * k};
    shapes.move(new_center);

    std::cout << "After scaling:\n";
    printShapes(shapes);
    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
