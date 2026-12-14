#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"
#include "../common/shape-utils.hpp"

namespace anikina
{
  void scaleAll(Shape ** shapes, std::size_t count, const point_t & scale_point, double scale_coefficient)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleRelativeTo(*shapes[i], scale_point, scale_coefficient);
    }
  }

  void deleteShapes(Shape ** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }

  void printFrame(const rectangle_t & frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height;
  }

  rectangle_t getTotalFrame(Shape ** shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double frame_left = frame.pos.x - frame.width / 2;
      const double frame_right = frame.pos.x + frame.width / 2;
      const double frame_bottom = frame.pos.y - frame.height / 2;
      const double frame_top = frame.pos.y + frame.height / 2;
      if (frame_left < left)
      {
        left = frame_left;
      }
      if (frame_right > right)
      {
        right = frame_right;
      }
      if (frame_bottom < bottom)
      {
        bottom = frame_bottom;
      }
      if (frame_top > top)
      {
        top = frame_top;
      }
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printInfo(Shape ** shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "Shape " << i + 1 << ": area " << area << "; frame: ";
      printFrame(shapes[i]->getFrameRect());
      std::cout << "\n";
    }
    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes, count));
    std::cout << "\n";
  }
}

int main()
{
  using namespace anikina;

  const std::size_t count = 3;
  Shape * shapes[count] = {};

  try
  {
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const double bubble_center = 5.0;
    const double bubble_radius = 2.0;
    const double bubble_pos_x = 5.5;
    const double bubble_pos_y = 4.5;
    const double ring_pos_x = -4.0;
    const double ring_pos_y = 4.0;
    const double ring_outer_radius = 3.0;
    const double ring_inner_radius = 1.0;

    shapes[0] = new Rectangle(rectangle_width, rectangle_height, point_t{1.0, 1.0});
    shapes[1] = new Bubble(point_t{bubble_center, bubble_center}, bubble_radius, point_t{bubble_pos_x, bubble_pos_y});
    shapes[2] = new Ring(point_t{ring_pos_x, ring_pos_y}, ring_outer_radius, ring_inner_radius);

    std::cout << "Before scaling:\n";
    printInfo(shapes, count);

    point_t scale_point{0.0, 0.0};
    double scale_coefficient = 0.0;
    std::cout << "Enter scaling point (x y) and scale coefficient:\n";
    if (!(std::cin >> scale_point.x >> scale_point.y >> scale_coefficient))
    {
      throw std::invalid_argument("invalid input");
    }

    scaleAll(shapes, count, scale_point, scale_coefficient);

    std::cout << "After scaling:\n";
    printInfo(shapes, count);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    deleteShapes(shapes, count);
    return 1;
  }

  deleteShapes(shapes, count);
  return 0;
}
