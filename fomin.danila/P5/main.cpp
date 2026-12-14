#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <algorithm>

#include "base-type.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "rubber.hpp"

namespace fomin
{
  rectangle_t getCommonFrame(const Shape* const* shapes, std::size_t count);
  void printShapeInfo(const Shape* const* shapes, std::size_t count);
  void scalingShapesToScalePoint(Shape* const* shapes, std::size_t count, const point_t& scale_pos, double factor);
}

const double rect_width_num = 4.0;
const double rect_height_num = 6.0;
const double pos_ring_x = 5.0;
const double pos_ring_y = 5.0;
const double bigger_rad_ring = 4.0;
const double lower_rad_ring = 2.0;
const double pos_rubber_bigger_x = -3.0;
const double pos_rubber_bigger_y = -3.0;
const double pos_rubber_lower_x = -1.0;
const double pos_rubber_lower_y = -3.0;
const double bigger_rad_rubber = 5.0;
const double lower_rad_rubber = 1.5;
const double divide_factor = 2.0;
const fomin::point_t& pos_rubber_lower = {pos_rubber_lower_x, pos_rubber_lower_y};
const fomin::point_t& pos_rubber_bigger = {pos_rubber_bigger_x, pos_rubber_bigger_y};
const fomin::point_t& pos_ring = {pos_ring_x, pos_ring_y};

int main()
{
  try
  {
    fomin::Rectangle rect({0.0, 0.0}, rect_width_num, rect_height_num);
    fomin::Ring ring(pos_ring, bigger_rad_ring, lower_rad_ring);
    fomin::Rubber rubber(pos_rubber_bigger, bigger_rad_rubber, pos_rubber_lower, lower_rad_rubber);
    const std::size_t shapes_count = 3;
    fomin::Shape* shapes[shapes_count] = {&rect, &ring, &rubber};
    std::cout << "Before scaling:" << "\n";
    fomin::printShapeInfo(shapes, shapes_count);
    std::cout << "Enter scale center and scale factor:" << "\n";
    fomin::point_t scale_center{0.0, 0.0};
    double factor = 0.0;

    if (!(std::cin >> scale_center.x >> scale_center.y >> factor))
    {
      std::cerr << "Invalid input format \n";
      return 1;
    }
    if (factor <= 0.0)
    {
      std::cerr << "Scale factor must be more than zero \n";
      return 1;
    }
    fomin::scalingShapesToScalePoint(shapes, shapes_count, scale_center, factor);
    std::cout << "after scaling \n";
    fomin::printShapeInfo(shapes, shapes_count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error:" << e.what() << "\n";
    return 1;
  }
  return 0;
}

namespace fomin
{
  rectangle_t getCommonFrame(const Shape* const* shapes, std::size_t count)
  {
    if (count == 0 || shapes == nullptr)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    const rectangle_t first_frame = shapes[0]->getFrameRectangle();
    double min_x = first_frame.pos.x - first_frame.width / divide_factor;
    double max_x = first_frame.pos.x + first_frame.width / divide_factor;
    double min_y = first_frame.pos.y - first_frame.height / divide_factor;
    double max_y = first_frame.pos.y + first_frame.height / divide_factor;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRectangle();
      min_x = std::min(min_x, frame.pos.x - frame.width / divide_factor);
      max_x = std::max(max_x, frame.pos.x + frame.width / divide_factor);
      min_y = std::min(min_y, frame.pos.y - frame.height / divide_factor);
      max_y = std::max(max_y, frame.pos.y + frame.height / divide_factor);
    }
    const double frameHeight = max_y - min_y;
    const double frameWidth = max_x - min_x;
    const point_t frameCenter = {min_x + frameWidth / divide_factor, min_y + frameHeight / divide_factor};
    return {frameWidth, frameHeight, frameCenter};
  }
  void printShapeInfo(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; i++)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRectangle();
      total_area += area;
      std::cout << "Shape #" << (i + 1) << "," << "Area = " << area << ", "
                << "FrameRectangle = {width: " << frame.width << ", " << "height: " << frame.height << " center:{"
                << frame.pos.x << "," << frame.pos.y << "}}" << "\n";
    }
    const rectangle_t common_frame = getCommonFrame(shapes, count);
    std::cout << "Total area: " << total_area << "\n"
              << "Common frameRectangle: {width: " << common_frame.width << " height: " << common_frame.height
              << " center:{" << common_frame.pos.x << "," << common_frame.pos.y << "}}" << "\n";
  }
  void scalingShapesToScalePoint(Shape* const* shapes, std::size_t count, const point_t& scale_pos, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t old_frame = shapes[i]->getFrameRectangle();
      shapes[i]->move(scale_pos);
      const rectangle_t new_frame = shapes[i]->getFrameRectangle();
      const double dx = (old_frame.pos.x - new_frame.pos.x) * factor;
      const double dy = (old_frame.pos.y - new_frame.pos.y) * factor;
      shapes[i]->scale(factor);
      shapes[i]->move(dx, dy);
    }
  }
}
