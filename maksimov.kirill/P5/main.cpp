#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/square.hpp"

namespace maksimov
{
  const double two = 2.0;

  struct shape_entry_t
  {
    Shape* shape;
    point_t center;
  };

  static rectangle_t computeBoundingFrame(const shape_entry_t* entries, std::size_t count)
  {
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = entries[i].shape->getFrameRect();
      const double left = frame.pos.x - frame.width / two;
      const double right = frame.pos.x + frame.width / two;
      const double bottom = frame.pos.y - frame.height / two;
      const double top = frame.pos.y + frame.height / two;
      if (i == 0 || left < min_x)
      {
        min_x = left;
      }
      if (i == 0 || right > max_x)
      {
        max_x = right;
      }
      if (i == 0 || bottom < min_y)
      {
        min_y = bottom;
      }
      if (i == 0 || top > max_y)
      {
        max_y = top;
      }
    }
    const point_t center{(min_x + max_x) / two, (min_y + max_y) / two};
    return rectangle_t{center, max_x - min_x, max_y - min_y};
  }

  static void printRect(const rectangle_t& frame)
  {
    std::cout << "Center (" << frame.pos.x << "; " << frame.pos.y << "), " << "width " << frame.width << ", height "
              << frame.height;
  }

  static void printInfo(const shape_entry_t* entries, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = entries[i].shape->getArea();
      total += area;
      std::cout << "Figure: " << (i + 1) << " area " << area << "\n";
      std::cout << "Bounding rectangle: ";
      printRect(entries[i].shape->getFrameRect());
      std::cout << "\n";
    }
    std::cout << "Total: " << total << "\n";
    std::cout << "Common bounding rectangle: ";
    printRect(computeBoundingFrame(entries, count));
    std::cout << "\n";
  }

  static void scaleAll(shape_entry_t* entries, std::size_t count, point_t pivot, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      shape_entry_t& entry = entries[i];
      const double dx = (k - 1) * (entry.center.x - pivot.x);
      const double dy = (k - 1) * (entry.center.y - pivot.y);
      entry.shape->scale(k);
      entry.shape->move(dx, dy);
      entry.center.x += dx;
      entry.center.y += dy;
    }
  }
}

int main()
{
  try
  {
    const maksimov::point_t rectCenter{0.0, 0.0};
    const maksimov::point_t squareCenter{5.0, 1.0};
    const maksimov::point_t hexagonCenter{-3.0, 2.0};
    const maksimov::point_t triangleCenter{2.0, -4.0};

    const double rectWidth = 4.0;
    const double rectHeight = 2.0;
    const double squareSide = 3.0;
    const double hexagonRadius = 2.0;
    const double hexagonVertices = 6.0;
    const double triangleRadius = 1.5;
    const double triangleVertices = 3.0;

    maksimov::Rectangle rect(rectCenter, rectWidth, rectHeight);
    maksimov::Square square(squareCenter, squareSide);
    maksimov::Regular hexagon(hexagonCenter, hexagonRadius, hexagonVertices);
    maksimov::Regular triangle(triangleCenter, triangleRadius, triangleVertices);

    maksimov::shape_entry_t entries[] = {
        {&rect, rectCenter},
        {&square, squareCenter},
        {&hexagon, hexagonCenter},
        {&triangle, triangleCenter},
    };
    const std::size_t count = sizeof(entries) / sizeof(entries[0]);

    std::cout << "Before scaling:\n";
    maksimov::printInfo(entries, count);

    maksimov::point_t pivot{0.0, 0.0};
    std::cout << "Enter scaling point (x y): ";
    if (!(std::cin >> pivot.x >> pivot.y))
    {
      std::cerr << "Error: point coordinates must be numbers\n";
      return 1;
    }

    double k = 0.0;
    std::cout << "Enter scaling coefficient: ";
    if (!(std::cin >> k))
    {
      std::cerr << "Error: coefficient must be a number\n";
      return 1;
    }
    if (k <= 0.0)
    {
      std::cerr << "Error: coefficient must be positive\n";
      return 1;
    }

    maksimov::scaleAll(entries, count, pivot, k);
    std::cout << "After scaling:\n";
    maksimov::printInfo(entries, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }

  return 0;
}
