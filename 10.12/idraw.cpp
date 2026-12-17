#include "idraw.hpp"

void sudakov::clear(IDraw** shps, size_t size)
{
  for (size_t i = 0; i < size; ++i) {
    delete shps[i];
  }
}

void sudakov::points(const IDraw* const* shps, size_t count, p_t** pts, size_t& sz)
{
  size_t capacity = 1;
  size_t size = 0;
  p_t* result = new p_t[capacity];
  try {
    for (size_t i = 0; i < count; ++i) {
      const p_t first = shps[i]->begin();
      p_t curr = first;
      do {
        if (size == capacity) {
          p_t* tmp = new p_t[capacity * 2];
          for (size_t j = 0; j < size; ++j) {
            tmp[j] = result[j];
          }
          delete[] result;
          result = tmp;
          capacity *= 2;
        }
        result[size++] = curr;
        curr = shps[i]->next(curr);
      } while (curr != first);
    }
  } catch (...) {
    delete[] result;
    throw;
  }
  *pts = result;
  sz = size;
}
