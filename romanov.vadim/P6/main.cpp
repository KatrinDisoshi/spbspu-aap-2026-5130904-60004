#include <iostream>
#include <limits>
#include "../common/constants.hpp"
#include "../common/Rectangle.hpp"
#include "../common/Complexquad.hpp"
#include "../common/Polygon.hpp"
#include "CompoundShape.hpp"

namespace romanov
{
  void scaleRelativeToPoint(Shape* shape, const point_t& p, double k);
  void printInfo(const CompoundShape* compound);
}
using namespace romanov;

int main()
{
  try
  {
    CompoundShape compound;

    const point_t r_pts[kRctPints] = {point_t(k0, k0), point_t(k2, k0), point_t(k2, k2), point_t(k0, k2)};
    compound.append(new Rectangle(k3, k1, point_t(k5, k2)));

    compound.append(new Rectangle(r_pts[0], r_pts[1], r_pts[2], r_pts[3]));

    compound.append(new Complexquad(point_t(k0, k0), point_t(k4, k4), point_t(k4, k0), point_t(k0, k4)));

    point_t p_pts[kPlgnPnts] = {point_t(k0, k0), point_t(k3, k0), point_t(k3, k3), point_t(k15, k4), point_t(k0, k3)};
    compound.append(new Polygon(p_pts, kPlgnPnts));

    std::cout << "--- BEFORE SCALING ---\n";
    printInfo(&compound);

    double px = k0;
    double py = k0;
    double k = k0;
    std::cout << "Enter scale point (x y) and coefficient (k): ";
    if (!(std::cin >> px >> py >> k))
    {
      std::cerr << "Error: invalid input format\n";
      return 1;
    }

    if (k <= k0)
    {
      std::cerr << "Error: coefficient must be positive\n";
      return 1;
    }

    const point_t scale_point(px, py);
    scaleRelativeToPoint(&compound, scale_point, k);

    std::cout << "--- AFTER SCALING ---\n";
    printInfo(&compound);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}

namespace romanov
{

  void scaleRelativeToPoint(Shape* shape, const point_t& p, double k)
  {
    const point_t c = shape->getFrameRect().getPos();
    shape->move(p);
    shape->scale(k);
    const point_t new_pos(p.getX() + k * (c.getX() - p.getX()), p.getY() + k * (c.getY() - p.getY()));
    shape->move(new_pos);
  }

  void printInfo(const CompoundShape* compound)
  {
    double total_area = k0;
    double min_x = std::numeric_limits< double >::max();
    double min_y = std::numeric_limits< double >::max();
    double max_x = std::numeric_limits< double >::lowest();
    double max_y = std::numeric_limits< double >::lowest();

    for (unsigned int i = 0; i < compound->size(); ++i)
    {
      const Shape& shape = compound->at(i);
      const double area = shape.getArea();
      total_area += area;
      std::cout << "Shape " << i + 1 << " area: " << area << "\n";

      const rectangle_t rect = shape.getFrameRect();
      std::cout << "Shape " << i + 1 << " frame rect: width=" << rect.getWidth() << ", height=" << rect.getHeight()
                << ", pos=(" << rect.getPos().getX() << ", " << rect.getPos().getY() << ")\n";

      const double r_min_x = rect.getPos().getX() - rect.getWidth() / k2;
      const double r_min_y = rect.getPos().getY() - rect.getHeight() / k2;
      const double r_max_x = rect.getPos().getX() + rect.getWidth() / k2;
      const double r_max_y = rect.getPos().getY() + rect.getHeight() / k2;

      if (r_min_x < min_x)
      {
        min_x = r_min_x;
      }
      if (r_min_y < min_y)
      {
        min_y = r_min_y;
      }
      if (r_max_x > max_x)
      {
        max_x = r_max_x;
      }
      if (r_max_y > max_y)
      {
        max_y = r_max_y;
      }
    }

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Global frame rect: width=" << (max_x - min_x) << ", height=" << (max_y - min_y) << ", pos=("
              << ((min_x + max_x) / k2) << ", " << ((min_y + max_y) / k2) << ")\n\n";
  }

}
