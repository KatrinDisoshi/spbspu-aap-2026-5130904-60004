#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "../common/xsquare.hpp"

#include "composite-shape.hpp"

namespace skiruta
{
  constexpr std::size_t FIRST_INDEX = 1;
  constexpr double RECTANGLE_WIDTH = 4.0;
  constexpr double RECTANGLE_HEIGHT = 6.0;
  constexpr double SQUARE_SIDE = 3.0;
  constexpr double SQUARE_CENTER_X = 2.0;
  constexpr double SQUARE_CENTER_Y = 1.0;
  constexpr double X_SQUARE_SIDE = 2.0;
  constexpr double X_SQUARE_CENTER_X = -2.0;
  constexpr double X_SQUARE_CENTER_Y = -1.0;

  void printShape(const Shape &shape, std::size_t index)
  {
    const rectangle_t frame = shape.getFrameRect();
    std::cout << "  figure " << index << ": area = " << shape.getArea() << ", frame: width = " << frame.width
              << ", height = " << frame.height << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printState(const CompositeShape &composite)
  {
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      printShape(composite.get(i), i + FIRST_INDEX);
    }

    const rectangle_t total = composite.getFrameRect();
    std::cout << "  total area = " << composite.getArea() << "\n"
              << "  total frame: width = " << total.width << ", height = " << total.height << ", center = ("
              << total.pos.x << ", " << total.pos.y << ")\n";
  }
}

int main()
{
  try
  {
    const skiruta::Rectangle rectangle(skiruta::RECTANGLE_WIDTH, skiruta::RECTANGLE_HEIGHT, skiruta::point_t{0.0, 0.0});
    const skiruta::Square square(
        skiruta::SQUARE_SIDE, skiruta::point_t{skiruta::SQUARE_CENTER_X, skiruta::SQUARE_CENTER_Y});
    const skiruta::XSquare x_square(
        skiruta::X_SQUARE_SIDE, skiruta::point_t{skiruta::X_SQUARE_CENTER_X, skiruta::X_SQUARE_CENTER_Y});

    skiruta::CompositeShape composite;
    composite.preappend(square);
    composite.append(rectangle);
    composite.append(x_square);

    std::cout << "Before scaling:\n";
    skiruta::printState(composite);

    skiruta::point_t center{};
    double factor = 0.0;
    std::cout << "Enter point coordinates and factor of scaling: ";
    if (!(std::cin >> center.x >> center.y >> factor))
    {
      std::cerr << "Error: wrong input\n";
      return 1;
    }
    if (factor <= 0.0)
    {
      std::cerr << "Error: factor must be positive\n";
      return 1;
    }

    skiruta::scaleFromPoint(composite, center, factor);

    std::cout << "After scaling:\n";
    skiruta::printState(composite);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }

  return 0;
}
