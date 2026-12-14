#include "functions.hpp"
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "../common/shape-utils.hpp"

namespace anikina
{
  void scaleAll(CompositeShape &shapes, const point_t &scale_point, double scale_coefficient)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleRelativeTo(shapes.get(i), scale_point, scale_coefficient);
    }
  }

  rectangle_t getTotalFrame(const CompositeShape &shapes)
  {
    rectangle_t total = shapes.first().getFrameRect();

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      total = unionFrame(total, shapes.get(i).getFrameRect());
    }

    return total;
  }

  void printInfo(const CompositeShape &shapes)
  {
    if (shapes.empty())
    {
      std::cout << "No shapes\n";
      return;
    }

    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      total_area += shapes.get(i).getArea();
      printShapeInfo(i + 1, shapes.get(i));
    }

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total frame: ";
    printFrameInfo(getTotalFrame(shapes));
    std::cout << "\n";
  }

  void demonstrateSpecialMethods(const CompositeShape &original)
  {
    CompositeShape copy(original);

    std::cout << "Copy constructor: original size " << original.size() << ", copy size " << copy.size() << "\n";

    CompositeShape moved(std::move(copy));

    std::cout << "Move constructor: moved size " << moved.size() << ", source is empty: " << copy.empty() << "\n";

    CompositeShape assigned;
    assigned = moved;

    std::cout << "Copy assignment: assigned size " << assigned.size() << ", source size " << moved.size() << "\n";

    CompositeShape move_assigned;
    move_assigned = std::move(moved);

    std::cout << "Move assignment: target size " << move_assigned.size() << ", source is empty: " << moved.empty()
              << "\n";
  }

  void demonstrateRemoval(const CompositeShape &original)
  {
    CompositeShape work(original);

    std::cout << "Work copy size: " << work.size() << "\n";

    work.dropFirst();
    std::cout << "After dropFirst: size " << work.size() << "\n";

    work.dropLast();
    std::cout << "After dropLast: size " << work.size() << "\n";

    work.remove(0);
    std::cout << "After remove(0): size " << work.size() << ", empty: " << work.empty() << "\n";

    work.append(original.last());
    work.preappend(original.first());

    std::cout << "After append(last) and preappend(first): size " << work.size() << "\n";

    work.clear();

    std::cout << "After clear: size " << work.size() << ", empty: " << work.empty() << "\n";

    try
    {
      work.at(0);
    }
    catch (const std::out_of_range &error)
    {
      std::cout << "Expected error: " << error.what() << "\n";
    }
  }
}
