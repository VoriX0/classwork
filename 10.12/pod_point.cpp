#include "pod_point.hpp"

bool sudakov::operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}
bool sudakov::operator!=(p_t a, p_t b)
{
  return !(a == b);
}
