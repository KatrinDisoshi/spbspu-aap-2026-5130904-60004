#include "../common/Complexquad.hpp"
#include "../common/Concave.hpp"
#include "../common/Rectangle.hpp"
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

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

  constexpr double half = 0.5;
  void scaleShapes(Shape *shapes[], point_t centers[], std::size_t size, const point_t &point, double coefficient);
  void printFrameRect(const rectangle_t &rectangle);
  rectangle_t getTotalFrameRect(Shape *shapes[], std::size_t size);
  void printShapes(Shape *shapes[], const char *names[], std::size_t size);
}

int main()
{
  const double pi = std::acos(-1.0);

  serdyukov::Rectangle rectangle(serdyukov::rectangle_width, serdyukov::rectangle_height,
      {serdyukov::rectangle_center_x, serdyukov::rectangle_center_y});

  serdyukov::Concave concave({serdyukov::concave_center_x, 0.0}, serdyukov::unit_distance, serdyukov::unit_distance,
      serdyukov::unit_distance, 0.0, pi * serdyukov::third_turn, pi * serdyukov::two_thirds_turn);

  serdyukov::Complexquad complexquad({serdyukov::complexquad_center_x, 0.0}, serdyukov::unit_distance,
      serdyukov::unit_distance, serdyukov::unit_distance, serdyukov::unit_distance, 0.0, pi * serdyukov::quarter_turn);

  serdyukov::Shape *shapes[] = {&rectangle, &concave, &complexquad};

  const char *names[] = {"Rectangle", "Concave", "Complexquad"};

  serdyukov::point_t centers[] = {{serdyukov::rectangle_center_x, serdyukov::rectangle_center_y},
      {serdyukov::concave_center_x, 0.0}, {serdyukov::complexquad_center_x, 0.0}};

  std::cout << std::fixed << std::setprecision(3);
  std::cout << "Before scaling" << '\n';
  const std::size_t size = sizeof(shapes) / sizeof(shapes[0]);
  serdyukov::printShapes(shapes, names, size);

  serdyukov::point_t scaling_point = {0, 0};
  double coefficient = 0.0;
  std::cout << "\n Enter scaling point x y : ";

  if (!(std::cin >> scaling_point.x >> scaling_point.y))
  {
    std::cerr << "Invalid scaling point\n";
    return 1;
  }
  std::cout << "\n Enter coefficient\n";
  if ((!(std::cin >> coefficient)) || coefficient <= 0.0)
  {
    std::cerr << "Invalid coefficient\n";
    return 1;
  }

  try
  {
    scaleShapes(shapes, centers, size, scaling_point, coefficient);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  std::cout << "\nAfter scaling:\n";
  serdyukov::printShapes(shapes, names, size);
  return 0;
}

void serdyukov::scaleShapes(
    Shape *shapes[], point_t centers[], std::size_t size, const point_t &point, double coefficient)
{
  for (std::size_t i = 0; i < size; ++i)
  {
    const double dx = (coefficient - 1.0) * (centers[i].x - point.x);

    const double dy = (coefficient - 1.0) * (centers[i].y - point.y);

    const point_t newCenter{centers[i].x + dx, centers[i].y + dy};

    shapes[i]->scale(coefficient);
    shapes[i]->move(dx, dy);

    centers[i] = newCenter;
  }
}
void serdyukov::printFrameRect(const rectangle_t &rectangle)
{
  std::cout << "  Width: " << rectangle.width << '\n';
  std::cout << "  Height: " << rectangle.height << '\n';
  std::cout << "  Center: (" << rectangle.pos.x << ", " << rectangle.pos.y << ")\n";
}
serdyukov::rectangle_t serdyukov::getTotalFrameRect(Shape *shapes[], std::size_t size)
{
  const rectangle_t first = shapes[0]->getFrameRect();

  double min_x = first.pos.x - first.width * half;
  double max_x = first.pos.x + first.width * half;
  double min_y = first.pos.y - first.height * half;
  double max_y = first.pos.y + first.height * half;

  for (std::size_t i = 1; i < size; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();

    min_x = std::min(min_x, frame.pos.x - frame.width * half);
    max_x = std::max(max_x, frame.pos.x + frame.width * half);

    min_y = std::min(min_y, frame.pos.y - frame.height * half);
    max_y = std::max(max_y, frame.pos.y + frame.height * half);
  }

  const point_t center{(min_x + max_x) * half, (min_y + max_y) * half};

  return rectangle_t(max_x - min_x, max_y - min_y, center);
}

void serdyukov::printShapes(Shape *shapes[], const char *names[], std::size_t size)
{
  double total_area = 0.0;

  for (std::size_t i = 0; i < size; ++i)
  {
    std::cout << '\n' << names[i] << '\n';

    const double area = shapes[i]->getArea();
    total_area += area;

    std::cout << "Area: " << area << '\n';

    std::cout << "Frame rectangle:\n";
    printFrameRect(shapes[i]->getFrameRect());
  }

  std::cout << "\nTotal area: " << total_area << '\n';

  std::cout << "\nOverall frame rectangle:\n";
  printFrameRect(getTotalFrameRect(shapes, size));
}
