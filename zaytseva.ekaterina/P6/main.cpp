#include <iostream>
#include <stdexcept>
#include <cstddef>
#include "composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/circle.hpp"
#include "../common/bubble.hpp"

namespace zaytseva
{
  void displayOne(const Shape& s, std::size_t idx);
  void displayAll(const CompositeShape& comp);
}

int main()
{
  const double w1 = 5.0, h1 = 2.0;
  const zaytseva::point_t p1 = {0.0, 0.0};
  const double r2 = 3.0;
  const zaytseva::point_t p2 = {4.0, 4.0};
  const zaytseva::point_t c3_center = {-2.0, -1.0};
  const zaytseva::point_t p3 = {-1.5, -1.0};
  const double r3 = 2.5;
  try
  {
    const zaytseva::Rectangle rect(w1, h1, p1);
    const zaytseva::Circle circ(r2, p2);
    const zaytseva::Bubble bub(c3_center, r3, p3);
    zaytseva::CompositeShape comp;
    comp.pushBack(rect);
    comp.pushFront(circ);
    comp.insertAt(1, bub);
    std::cout << "State before scaling\n";
    zaytseva::displayAll(comp);
    zaytseva::point_t pivot = {0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter x, y and k: ";
    if (!(std::cin >> pivot.x >> pivot.y >> k))
    {
      std::cerr << "Error: invalid input format.\n";
      return 1;
    }
    if (k <= 0.0)
    {
      std::cerr << "Error: multiplier must be > 0.\n";
      return 1;
    }
    comp.scale(pivot, k);
    std::cout << "\n";
    std::cout << "State after scaling\n";
    zaytseva::displayAll(comp);
    std::cout << "Removing shapes\n";
    comp.popFront();
    comp.popBack();
    zaytseva::displayAll(comp);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Exception: " << e.what() << "\n";
    return 1;
  }
  return 0;
}

namespace zaytseva
{
  void displayOne(const Shape& s, std::size_t idx)
  {
    const zaytseva::rectangle_t rect = s.getFrameRect();
    std::cout << "Shape " << idx + 1 << ":\n"
              << "Area: " << s.getArea() << "\n"
              << "Frame: width = " << rect.width
              << ", height = " << rect.height
              << ", center = (" << rect.pos.x << ", " << rect.pos.y << ")\n";
  }

  void displayAll(const CompositeShape& comp)
  {
    std::cout << "Total shapes: " << comp.getSize() << "\n";
    for (std::size_t i = 0; i < comp.getSize(); ++i)
    {
      displayOne(comp.get(i), i);
    }
    const zaytseva::rectangle_t common = comp.getFrameRect();
    std::cout << "Total area: " << comp.getArea() << "\n";
    std::cout << "Total frame: width = " << common.width
              << ", height = " << common.height
              << ", center = (" << common.pos.x << ", " << common.pos.y << ")\n\n";
  }
}
