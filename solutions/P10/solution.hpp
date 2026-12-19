#include "../10.01/solution.hpp"
#pragma once
#include "experiment.hpp"

#include "../10.07/solution.hpp"
#include "../10.10/solution.hpp"
tuple<D, int, double> solve_grid(const D &b, int n, double tolerance, int steps,
                                 bool matrix_free) {
  valid(n > 0 && int(b.size()) == n * n && steps >= 0 && tolerance > 0);
  if (!matrix_free)
    return solver(poisson(n), b, tolerance, steps, true);
  D x(n * n), r = b, p = b;
  int i = 0;
  double rr = dotd(r, r), stop = tolerance * max(1., sqrt(rr));
  while (i < steps && sqrt(rr) > stop) {
    auto q = stencil(p, n);
    double alpha = rr / dotd(q, p);
    for (int j = 0; j < n * n; j++) {
      x[j] += alpha * p[j];
      r[j] -= alpha * q[j];
    }
    double next = dotd(r, r);
    for (int j = 0; j < n * n; j++)
      p[j] = r[j] + next / rr * p[j];
    rr = next;
    i++;
  }
  auto e = stencil(x, n);
  for (int j = 0; j < n * n; j++)
    e[j] -= b[j];
  return {x, i, sqrt(dotd(e, e))};
}
