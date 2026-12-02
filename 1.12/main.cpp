#include <cstddef>
#include <cassert>
#include <stdexcept>

namespace sudakov {
struct p_t { int x, y; };

struct IDraw {
  virtual p_t begin() const = 0;
  virtual p_t next(p_t curr) const = 0;
  virtual ~IDraw() = default;
};

bool operator==(p_t a, p_t b) {
  return a.x == b.x and a.y == b.y;
}

bool operator!=(p_t a, p_t b) {
  return !(a == b);
}

template< class T >
T* extend(const T* a, size_t sz, size_t d) {
  T* r = new T[sz + d];
  for (size_t i = 0; i < sz; ++i) {
    try {
      r[i] = a[i];
    } catch (...) {
      delete [] r;
      throw;
    }
  }
  return r;
}

void points(const IDraw& shp, p_t** pts, size_t& sz) {
  p_t first = shp.begin();
  p_t curr = first;
  size_t cap_res = 1, sz_res = 0;
  p_t* res = new p_t[cap_res];
  try {
    do {
      if (sz_res == cap_res) {
        p_t* tmp = extend(res, sz_res, sz_res);
        delete [] res;
        res = tmp;
        cap_res *= 2;
      }
      res[sz_res++] = curr;
      curr = shp.next(curr);
    } while (curr != first);
  } catch (...) {
    delete [] res;
    throw;
  }
  sz = sz_res;
  *pts = res;
}

struct Pt: IDraw {
  explicit Pt(p_t t);
  p_t begin() const override;
  p_t next(p_t) const override;
 private:
  p_t a;
};

Pt::Pt(p_t t):
 a{t}
{}

p_t Pt::begin() const {
  return a;
}

p_t Pt::next(p_t) const {
  return a;
}

struct Rect: IDraw {
  Rect(p_t left, p_t right);
  p_t begin() const override;
  p_t next(p_t curr) const override;
 private:
  p_t a, b;
};

Rect::Rect(p_t left, p_t right):
 a{left},
 b{right}
{
  if (a.x >= b.x or a.y >= b.y) {
    throw std::invalid_argument("Incorrect rectangle");
  }
}

p_t Rect::begin() const {
  return a;
}

p_t Rect::next(p_t curr) const {
  if (curr == a) {
    return p_t{b.x, a.y};
  }
  if (curr == p_t{b.x, a.y}) {
    return b;
  }
  if (curr == b) {
    return p_t{a.x, b.y};
  }
  if (curr == p_t{a.x, b.y}) {
    return a;
  }
  throw std::invalid_argument("Point is not a rectangle vertex");
}
}

int main() {
  sudakov::Pt pt(sudakov::p_t{1, 2});
  sudakov::Rect rect(sudakov::p_t{0, 0}, sudakov::p_t{3, 2});
  sudakov::p_t* dots = nullptr;
  size_t sz = 0;
  try {
    sudakov::points(pt, &dots, sz);
    assert(sz == 1 and "bad points extraction");
    assert((dots[0] == sudakov::p_t{1, 2}) and "bad point inside");
    delete [] dots;
    dots = nullptr;

    sudakov::points(rect, &dots, sz);
    assert(sz == 4 and "bad rectangle points extraction");
    assert((dots[0] == sudakov::p_t{0, 0}));
    assert((dots[1] == sudakov::p_t{3, 0}));
    assert((dots[2] == sudakov::p_t{3, 2}));
    assert((dots[3] == sudakov::p_t{0, 2}));
  } catch (...) {
    delete [] dots;
    return 1;
  }
  delete [] dots;
  return 0;
}
