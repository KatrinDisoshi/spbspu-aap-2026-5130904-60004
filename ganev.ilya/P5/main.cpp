#include <iostream>
#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"
#include "diamond.hpp"

namespace ganev
{
  void printShapes(Shape* shapes[], int count);
  void scaleAll(Shape* shapes[], int count, const point_t& pivot, double coefficient);
}

int main()
{
  try
  {
    const double rectangle_width = 4.0;
    const double rectangle_height = 6.0;

    const double rectangle_x = 2.0;
    const double rectangle_y = 3.0;

    const double xquare_diagonal = 4.0;
    const double xquare_x = -3.0;
    const double xquare_y = 2.0;

    const double diamond_diagonal_x = 6.0;
    const double diamond_diagonal_y = 4.0;
    const double diamond_x = 5.0;
    const double diamond_y = -2.0;
    Rectangle rect(rectangle_width, rectangle_height, {rectangle_x, rectangle_y});
    Xquare xq(xquare_diagonal, {xquare_x, xquare_y});
    Diamond diam(diamond_diagonal_x, diamond_diagonal_y, {diamond_x, diamond_y});

    Shape* shapes[] = {&rect, &xq, &diam};

    const int count = 3;

    std::cout << "Before scaling:\n";
    ganev::printShapes(shapes, count);
    std::cout << "\n";

    point_t pivot{0.0, 0.0};
    double coeff = 0.0;

    if (!(std::cin >> pivot.x >> pivot.y))
    {
      throw std::invalid_argument("Invalid coordinates");
    }
    if (!(std::cin >> coeff))
    {
      throw std::invalid_argument("Invalid coefficient");
    }
    ganev::scaleAll(shapes, count, pivot, coeff);

    std::cout << "After scaling\n";
    ganev::printShapes(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}

void ganev::printShapes(Shape* shapes[], int count)
{
  double total_area = 0.0;

  double min_x = 0.0;
  double max_x = 0.0;
  double min_y = 0.0;
  double max_y = 0.0;

  for (int i = 0; i < count; i++)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();

    std::cout << i << "Area: " << shapes[i]->getArea() << "\n";
    std::cout << "Frame width " << frame.width << "\n";
    std::cout << "Frame height " << frame.height << "\n";
    std::cout << "Center " << frame.pos.x << " " << frame.pos.y << "\n";
    total_area += shapes[i]->getArea();

    const double left = frame.pos.x - frame.width / 2.0;
    const double right = frame.pos.x + frame.width / 2.0;
    const double bottom = frame.pos.y - frame.height / 2.0;
    const double top = frame.pos.y + frame.height / 2.0;

    if (i == 0)
    {
      min_x = left;
      max_x = right;
      min_y = bottom;
      max_y = top;
    }
    else
    {
      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }
  }
  const double half = 2.0;
  std::cout << "Total area: " << total_area << "\n";
  std::cout << "Total frame rectangle width: " << max_x - min_x << "\n";
  std::cout << "Total frame rectangle height: " << max_y - min_y << "\n";
  std::cout << "Center: " << (min_x + max_x) / half << " " << (min_y + max_y) / half << "\n";
}

void ganev::scaleAll(Shape* shapes[], int count, const point_t& pivot, double coefficient)
{
  if (coefficient <= 0)
  {
    throw std::invalid_argument("Invalid scaling argument");
  }

  for (int i = 0; i < count; i++)
  {
    const point_t center = shapes[i]->getFrameRect().pos;
    shapes[i]->move(pivot);
    shapes[i]->scale(coefficient);
    shapes[i]->move((center.x - pivot.x) * coefficient, (center.y - pivot.y) * coefficient);
  }
}
