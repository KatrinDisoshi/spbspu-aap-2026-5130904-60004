
#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "composite-shape.hpp"
#include "functions.hpp"
#include <exception>
#include <iostream>
#include <stdexcept>

int main()
{
  using namespace anikina;

  try
  {
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const double second_width = 2.0;
    const double second_height = 3.0;
    const double bubble_center = 5.0;
    const double bubble_radius = 2.0;
    const double bubble_pos_x = 5.5;
    const double bubble_pos_y = 4.5;
    const double ring_pos_x = -4.0;
    const double ring_pos_y = 4.0;
    const double ring_outer_radius = 3.0;
    const double ring_inner_radius = 1.0;

    const point_t first_rectangle_pos{1.0, 1.0};
    const point_t second_rectangle_pos{-2.0, -0.5};

    CompositeShape shapes;

    shapes.append(Rectangle(rectangle_width, rectangle_height, first_rectangle_pos));
    shapes.append(Bubble(point_t{bubble_center, bubble_center}, bubble_radius, point_t{bubble_pos_x, bubble_pos_y}));
    shapes.preappend(Ring(point_t{ring_pos_x, ring_pos_y}, ring_outer_radius, ring_inner_radius));
    shapes.add(2, Rectangle(second_width, second_height, second_rectangle_pos));

    std::cout << "Composite shape size: " << shapes.size() << ", empty: " << shapes.empty() << "\n";

    std::cout << "First shape area: " << shapes.first().getArea() << ", last shape area: " << shapes.last().getArea()
              << "\n";

    std::cout << "Shape at(1) area: " << shapes.at(1).getArea() << "\n";

    demonstrateSpecialMethods(shapes);
    demonstrateRemoval(shapes);

    std::cout << "Before scaling:\n";
    printInfo(shapes);

    point_t scale_point{0.0, 0.0};
    double scale_coefficient = 0.0;

    std::cout << "Enter scaling point (x y) and scale coefficient:\n";

    if (!(std::cin >> scale_point.x >> scale_point.y >> scale_coefficient))
    {
      throw std::invalid_argument("invalid input");
    }

    scaleAll(shapes, scale_point, scale_coefficient);

    std::cout << "After scaling:\n";
    printInfo(shapes);
  }
  catch (const std::invalid_argument &error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }
  catch (const std::out_of_range &error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 2;
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 3;
  }

  return 0;
}
