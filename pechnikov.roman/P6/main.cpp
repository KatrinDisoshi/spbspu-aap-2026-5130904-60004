#include "CompositeShape.hpp"
#include "../common/Rectangle.hpp"
#include "../common/Circle.hpp"
#include "../common/Diamond.hpp"
#include <iostream>

namespace pechnikov
{
  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width=" << frame.width;
    std::cout << " height=" << frame.height;
    std::cout << " pos=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printShapes(const CompositeShape& shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.get(i);
      std::cout << "Shape " << i + 1 << "\nArea: " << shape.getArea() << "\nFrame: ";
      printFrame(shape.getFrameRect());
    }
    std::cout << "Total area: " << shapes.getArea() << "\nTotal frame: ";
    printFrame(shapes.getFrameRect());
  }
  void niceshape(CompositeShape& shape, point_t tochka, double k)
  {
    const rectangle_t rec = shape.getFrameRect();
    const point_t oldpos = rec.pos;
    const double dx = tochka.x - oldpos.x;
    const double dy = tochka.y - oldpos.y;
    shape.scale(k);
    shape.move({oldpos.x + dx - k * dx, oldpos.y + dy - k * dy});
  }
}

int main()
{
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const pechnikov::point_t rect_pos = {1.0, 1.0};

  const pechnikov::rectangle_t rect2_data{6.0, 4.0, {-2.0, -1.0}};

  const double radius = 5.0;
  const pechnikov::point_t circ_pos = {8.0, 3.0};

  const double diag_x = 3.0;
  const double diag_y = 1.5;
  const pechnikov::point_t diam_pos = {-4.0, 2.0};

  try
  {
    const pechnikov::Rectangle rectangle(rect_width, rect_height, rect_pos);
    const pechnikov::Circle circle(radius, circ_pos);
    const pechnikov::Diamond diamond(diag_x, diag_y, diam_pos);
    const pechnikov::Rectangle rectangle2(rect2_data.width, rect2_data.height, rect2_data.pos);

    pechnikov::CompositeShape shapes;
    shapes.append(circle);
    shapes.preappend(rectangle);
    shapes.add(1, diamond);
    shapes.append(rectangle2);

    std::cout << "Before scaling:\n";
    pechnikov::printShapes(shapes);
    std::cout << "Enter x, y and scale factor:\n";
    pechnikov::point_t tochka{};
    double k = 0.0;
    if (!(std::cin >> tochka.x >> tochka.y >> k))
    {
      std::cerr << "Invalid x, y or factor scale\n";
      return 1;
    }
    pechnikov::niceshape(shapes, tochka, k);
    std::cout << "After scaling:\n";
    pechnikov::printShapes(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
