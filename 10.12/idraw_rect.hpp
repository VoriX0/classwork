#ifndef IDRAW_RECT_HPP
#define IDRAW_RECT_HPP

#include "idraw.hpp"
#include "pod_point.hpp"

namespace sudakov {
  struct Rect: IDraw {
    Rect(p_t left, p_t right);
    p_t begin() const override;
    p_t next(p_t curr) const override;
   private:
    p_t a, b;
  };
}

#endif
