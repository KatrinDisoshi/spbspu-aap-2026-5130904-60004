
#include "CompositeShape.hpp"
#include "../common/Rectangle.hpp"
#include "../common/Concave.hpp"
#include "../common/Complexquad.hpp"

#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <iomanip>

namespace serdyukov
{
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;

  constexpr double rectangle_center_x = 2.0;
  constexpr double rectangle_center_y = 1.0;

  constexpr double concave_center_x = -2.0;
  constexpr double complexquad_center_x = 3.0;

  constexpr double unit_distance = 1.0;
  constexpr double third_turn = 2.0 / 3.0;
  constexpr double two_thirds_turn = 4.0 / 3.0;
  constexpr double quarter_turn = 1.0 / 2.0;

  constexpr std::size_t figure_count = 3;
  constexpr std::size_t reserve_capacity = 10;

  void printShape(const Shape& shape);
  void printFrameRect(const rectangle_t& rectangle);
  void printComposite(const CompositeShape& composite);

  void scaleShapes(CompositeShape& composite, point_t centers[], const point_t& point, double coefficient);
}

int main()
{
  std::cout << std::fixed << std::setprecision(3);
  const double pi = std::acos(-1.0);

  try
  {
    const serdyukov::Rectangle rectangle(serdyukov::rectangle_width, serdyukov::rectangle_height,
        {serdyukov::rectangle_center_x, serdyukov::rectangle_center_y});

    const serdyukov::Concave concave({serdyukov::concave_center_x, 0.0}, serdyukov::unit_distance,
        serdyukov::unit_distance, serdyukov::unit_distance, 0.0, pi * serdyukov::third_turn,
        pi * serdyukov::two_thirds_turn);

    const serdyukov::Complexquad complexquad({serdyukov::complexquad_center_x, 0.0}, serdyukov::unit_distance,
        serdyukov::unit_distance, serdyukov::unit_distance, serdyukov::unit_distance, 0.0,
        pi * serdyukov::quarter_turn);

    serdyukov::CompositeShape composite;

    composite.append(rectangle);
    composite.append(concave);
    composite.preappend(complexquad);

    serdyukov::point_t centers[serdyukov::figure_count] = {{serdyukov::complexquad_center_x, 0.0},
        {serdyukov::rectangle_center_x, serdyukov::rectangle_center_y}, {serdyukov::concave_center_x, 0.0}};

    std::cout << "Initial composite:\n";
    serdyukov::printComposite(composite);

    std::cout << "\nNumber of figures: " << composite.size() << '\n';
    std::cout << "Capacity: " << composite.capacity() << '\n';

    std::cout << "\nFirst figure:\n";
    serdyukov::printShape(composite.first());

    std::cout << "\nLast figure:\n";
    serdyukov::printShape(composite.last());

    composite.add(1, rectangle);

    std::cout << "\nAfter add:\n";
    std::cout << "Number of figures: " << composite.size() << '\n';

    composite.remove(1);
    composite.reserve(serdyukov::reserve_capacity);

    std::cout << "\nAfter remove and reserve:\n";
    std::cout << "Size: " << composite.size() << ", capacity: " << composite.capacity() << '\n';

    composite.shrink();

    std::cout << "\nAfter shrink:\n";
    std::cout << "Size: " << composite.size() << ", capacity: " << composite.capacity() << '\n';

    serdyukov::CompositeShape copied(composite);

    serdyukov::point_t scaling_point = {};
    double coefficient = 0.0;

    std::cout << "\nEnter scaling point coordinates (x y): ";

    if (!(std::cin >> scaling_point.x >> scaling_point.y))
    {
      throw std::invalid_argument("Invalid input for scaling point.");
    }

    std::cout << "Enter scaling coefficient: ";

    if (!(std::cin >> coefficient))
    {
      throw std::invalid_argument("Invalid input for scaling coefficient.");
    }

    serdyukov::scaleShapes(copied, centers, scaling_point, coefficient);
    std::cout << "\n ---------------------------------------------------------- \n";

    std::cout << "\nOriginal composite:\n";
    serdyukov::printComposite(composite);

    std::cout << "\nCopied composite after scaling:\n";
    serdyukov::printComposite(copied);

    serdyukov::CompositeShape moved(std::move(copied));

    std::cout << "\nMoved composite:\n";
    serdyukov::printComposite(moved);

    std::cout << "\nMoved-from object is empty: ";

    if (copied.empty())
    {
      std::cout << "yes\n";
    }
    else
    {
      std::cout << "no\n";
    }

    moved.dropFirst();
    moved.dropLast();

    std::cout << "\nAfter dropFirst and dropLast:\n";
    std::cout << "Size: " << moved.size() << '\n';

    moved.clear();

    std::cout << "After clear, empty: ";

    if (moved.empty())
    {
      std::cout << "yes\n";
    }
    else
    {
      std::cout << "no\n";
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "ERROR: " << e.what() << '\n';
    return 1;
  }

  return 0;
}

namespace serdyukov
{
  void printFrameRect(const rectangle_t& rectangle)
  {
    std::cout << rectangle.width << " x " << rectangle.height << ", center: (" << rectangle.pos.x << ", "
              << rectangle.pos.y << ")\n";
  }

  void printShape(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Area: " << shape.getArea() << '\n';
    std::cout << "Frame rectangle: ";
    printFrameRect(frame);
  }

  void printComposite(const CompositeShape& composite)
  {
    if (composite.empty())
    {
      std::cout << "Composite is empty.\n";
      return;
    }

    double total_area = 0.0;

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "\nFigure " << i + 1 << ":\n";

      const Shape& shape = composite.at(i);

      printShape(shape);
      total_area += shape.getArea();
    }

    std::cout << "\nTotal area: " << total_area << '\n';

    std::cout << "Frame rectangle: ";
    printFrameRect(composite.getFrameRect());
  }

  void scaleShapes(CompositeShape& composite, point_t centers[], const point_t& point, double coefficient)
  {
    if (centers == nullptr || coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters.");
    }

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      Shape& shape = composite.at(i);

      const point_t new_center
          = {point.x + coefficient * (centers[i].x - point.x), point.y + coefficient * (centers[i].y - point.y)};

      shape.scale(coefficient);
      shape.move(new_center);

      centers[i] = new_center;
    }
  }
}
