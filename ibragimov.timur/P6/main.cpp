#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "../common/xsquare.hpp"

#include "composite-shape.hpp"

namespace ibragimov
{
  void printFrame(const rectangle_t &frame);
  void printShapes(const CompositeShape &composite);
  double getTotalArea(const CompositeShape &composite);
  rectangle_t getTotalFrameRect(const CompositeShape &composite);
  void scaleAboutPoint(Shape &shape, const point_t &point, double k);
  void scaleAll(CompositeShape &composite, const point_t &point, double k);
  void printState(const CompositeShape &composite);
}

int main()
try
{
  const double rectangle_width = 4.0;
  const double rectangle_height = 6.0;
  const ibragimov::point_t rectangle_pos = {0.0, 0.0};

  const double square_side = 5.0;
  const ibragimov::point_t square_pos = {2.0, 2.0};

  const double xsquare_side = 7.0;
  const ibragimov::point_t xsquare_pos = {2.0, 3.0};

  ibragimov::CompositeShape composite;
  composite.append(new ibragimov::Rectangle(rectangle_width, rectangle_height, rectangle_pos));
  composite.append(new ibragimov::Square(square_side, square_pos));
  composite.append(new ibragimov::Xsquare(xsquare_side, xsquare_pos));

  std::cout << "Before scaling:\n";
  ibragimov::printState(composite);

  ibragimov::point_t point{};
  double k = 0.0;
  std::cout << "Enter point (x y) and scale(k): ";
  if (!(std::cin >> point.x >> point.y >> k))
  {
    throw std::invalid_argument("Wrong input");
  }
  if (k <= 0.0)
  {
    throw std::invalid_argument("K must be > 0");
  }

  ibragimov::scaleAll(composite, point, k);

  std::cout << "After scaling:\n";
  ibragimov::printState(composite);
  return 0;
}
catch (const std::invalid_argument &e)
{
  std::cerr << "Error: " << e.what() << '\n';
  return 1;
}
catch (const std::exception &e)
{
  std::cerr << "Error: " << e.what() << '\n';
  return 2;
}

void ibragimov::printFrame(const rectangle_t &frame)
{
  std::cout << "width = " << frame.width << ", height = " << frame.height;
  std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

void ibragimov::printShapes(const CompositeShape &composite)
{
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    std::cout << "Shape " << (i + 1) << ": area = " << composite.at(i).getArea() << ", frame: ";
    printFrame(composite.at(i).getFrameRect());
  }
}

double ibragimov::getTotalArea(const CompositeShape &composite)
{
  double sum_area = 0.0;
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    sum_area += composite.at(i).getArea();
  }
  return sum_area;
}

ibragimov::rectangle_t ibragimov::getTotalFrameRect(const CompositeShape &composite)
{
  if (composite.empty())
  {
    return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
  }

  rectangle_t frame = composite.at(0).getFrameRect();
  double min_x = frame.pos.x - frame.width / 2;
  double max_x = frame.pos.x + frame.width / 2;
  double min_y = frame.pos.y - frame.height / 2;
  double max_y = frame.pos.y + frame.height / 2;

  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    frame = composite.at(i).getFrameRect();
    min_x = std::min(min_x, frame.pos.x - frame.width / 2);
    max_x = std::max(max_x, frame.pos.x + frame.width / 2);
    min_y = std::min(min_y, frame.pos.y - frame.height / 2);
    max_y = std::max(max_y, frame.pos.y + frame.height / 2);
  }

  const double width_n = max_x - min_x;
  const double height_n = max_y - min_y;
  return rectangle_t{width_n, height_n, point_t{min_x + width_n / 2, min_y + height_n / 2}};
}

void ibragimov::scaleAboutPoint(Shape &shape, const point_t &point, double k)
{
  const rectangle_t frame = shape.getFrameRect();
  const double dx = frame.pos.x - point.x;
  const double dy = frame.pos.y - point.y;

  shape.move(point);
  shape.scale(k);
  shape.move(dx * k, dy * k);
}

void ibragimov::scaleAll(CompositeShape &composite, const point_t &point, double k)
{
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    scaleAboutPoint(composite.at(i), point, k);
  }
}

void ibragimov::printState(const CompositeShape &composite)
{
  printShapes(composite);
  std::cout << "Total area = " << getTotalArea(composite) << '\n';
  std::cout << "Total frame: ";
  printFrame(getTotalFrameRect(composite));
}
