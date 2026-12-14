#include <cstddef>
#include <exception>
#include <iostream>
#include <utility>
#include "composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/square.hpp"

namespace maksimov
{
  const double two = 2.0;

  static rectangle_t computeBoundingFrame(const CompositeShape &comp)
  {
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;
    for (std::size_t i = 0; i < comp.size(); ++i)
    {
      const rectangle_t frame = comp.get(i).getFrameRect();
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

  static void printRect(const rectangle_t &frame)
  {
    std::cout << "Center (" << frame.pos.x << "; " << frame.pos.y << "), " << "width " << frame.width << ", height "
              << frame.height;
  }

  static void printInfo(const CompositeShape &comp)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < comp.size(); ++i)
    {
      const double area = comp.get(i).getArea();
      total += area;
      std::cout << "Figure: " << (i + 1) << " area " << area << "\n";
      std::cout << "Bounding rectangle: ";
      printRect(comp.get(i).getFrameRect());
      std::cout << "\n";
    }
    std::cout << "Total: " << total << "\n";
    std::cout << "Common bounding rectangle: ";
    printRect(computeBoundingFrame(comp));
    std::cout << "\n";
  }

  static void scaleAll(CompositeShape &comp, point_t *centers, point_t pivot, double coefficient)
  {
    for (std::size_t i = 0; i < comp.size(); ++i)
    {
      const double dx = (coefficient - 1.0) * (centers[i].x - pivot.x);
      const double dy = (coefficient - 1.0) * (centers[i].y - pivot.y);
      comp.get(i).scale(coefficient);
      comp.get(i).move(dx, dy);
      centers[i].x += dx;
      centers[i].y += dy;
    }
  }
}

int main()
{
  try
  {
    const maksimov::point_t rectCenter{0.0, 0.0};
    const double rectWidth = 4.0;
    const double rectHeight = 2.0;
    const maksimov::Rectangle rect(rectCenter, rectWidth, rectHeight);

    const maksimov::point_t squareCenter{5.0, 1.0};
    const double squareSide = 3.0;
    const maksimov::Square square(squareCenter, squareSide);

    const maksimov::point_t hexagonCenter{-3.0, 2.0};
    const double hexagonRadius = 2.0;
    const double hexagonVertices = 6.0;
    const maksimov::Regular hexagon(hexagonCenter, hexagonRadius, hexagonVertices);

    const maksimov::point_t triangleCenter{2.0, -4.0};
    const double triangleRadius = 1.5;
    const double triangleVertices = 3.0;
    const maksimov::Regular triangle(triangleCenter, triangleRadius, triangleVertices);
    const std::size_t triangleIndex = 2;

    maksimov::CompositeShape figures;
    figures.append(rect);
    figures.append(square);
    figures.preappend(hexagon);
    figures.add(triangleIndex, triangle);

    maksimov::CompositeShape backup(figures);
    const maksimov::CompositeShape moved(std::move(backup));
    std::cout << "Moved copy size: " << moved.size() << "\n";

    std::cout << "Before scaling:\n";
    maksimov::printInfo(figures);

    maksimov::point_t pivot{0.0, 0.0};
    std::cout << "Enter scaling point (x y): ";
    if (!(std::cin >> pivot.x >> pivot.y))
    {
      std::cerr << "Error: point coordinates must be numbers\n";
      return 1;
    }

    double coefficient = 0.0;
    std::cout << "Enter scaling coefficient: ";
    if (!(std::cin >> coefficient))
    {
      std::cerr << "Error: coefficient must be a number\n";
      return 1;
    }
    if (coefficient <= 0.0)
    {
      std::cerr << "Error: coefficient must be positive\n";
      return 1;
    }

    maksimov::point_t centers[] = {hexagonCenter, rectCenter, triangleCenter, squareCenter};
    maksimov::scaleAll(figures, centers, pivot, coefficient);
    std::cout << "After scaling:\n";
    maksimov::printInfo(figures);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }

  return 0;
}
