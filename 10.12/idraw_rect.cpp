#include "idraw_rect.hpp"
#include <stdexcept>

namespace sudakov {
  Rect::Rect(p_t left, p_t right):
    a{left},
    b{right}
  {
    if (a.x >= b.x or a.y >= b.y) {
      throw std::invalid_argument("Incorrect rectangle");
    }
  }

  p_t Rect::begin() const
  {
    return a;
  }

  p_t Rect::next(p_t curr) const
  {
    if (curr.y == a.y and curr.x >= a.x and curr.x < b.x) {
      return {curr.x + 1, curr.y};
    }
    if (curr.x == b.x and curr.y >= a.y and curr.y < b.y) {
      return {curr.x, curr.y + 1};
    }
    if (curr.y == b.y and curr.x > a.x and curr.x <= b.x) {
      return {curr.x - 1, curr.y};
    }
    if (curr.x == a.x and curr.y > a.y and curr.y <= b.y) {
      return {curr.x, curr.y - 1};
    }
    throw std::invalid_argument("Point outside rectangle border");
  }
}
