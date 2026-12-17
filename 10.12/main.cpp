#include <cstddef>
#include <exception>
#include <iostream>
#include "paint.hpp"

int main()
{
  constexpr size_t count = 3;
  sudakov::IDraw* shapes[count] = {};
  sudakov::p_t* dots = nullptr;
  char* cnv = nullptr;
  int ret = 0;

  try {
    shapes[0] = new sudakov::Rect({-6, -2}, {2, 2});
    shapes[1] = new sudakov::Rect({-2, -4}, {6, 0});
    shapes[2] = new sudakov::Pt({0, -1});

    size_t size = 0;
    sudakov::points(shapes, count, &dots, size);
    const sudakov::frame_t fr = sudakov::frame(dots, size);
    cnv = sudakov::canvas(fr);
    sudakov::draw(fr, cnv, dots, size);
    sudakov::out(std::cout, fr, cnv);
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    ret = 1;
  }

  delete[] cnv;
  delete[] dots;
  sudakov::clear(shapes, count);
  return ret;
}
