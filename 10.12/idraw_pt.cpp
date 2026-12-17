#include "idraw_pt.hpp"

sudakov::Pt::Pt(p_t t):
 a{t}
{}
sudakov::p_t sudakov::Pt::begin() const
{
  return a;
}
sudakov::p_t sudakov::Pt::next(p_t) const
{
  return a;
}

