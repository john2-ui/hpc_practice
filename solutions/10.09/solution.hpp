#pragma once
#include "experiment.hpp"

#include "../10.04/solution.hpp"
tuple<D, int, double> solver(const CSR &a, const D &b, double eps, int limit, bool pre) {
  valid(a.rows == a.cols && b.size() == size_t(a.rows) && eps > 0 && limit >= 0);
  int n = a.rows;
  D x(n), r = b, di(n, 1);
  if (pre)
    for (int i = 0; i < n; i++) {
      double d = 0;
      for (int j = a.ptr[i]; j < a.ptr[i + 1]; j++)
        if (a.col[j] == i)
          d += a.val[j];
      valid(d > 0);
      di[i] = 1 / d;
    }
  auto scale = [&](D v) {
    for (int i = 0; i < n; i++)
      v[i] *= di[i];
    return v;
  };
  D z = scale(r), p = z;
  double rz = dotd(r, z);
  int iter = 0;
  double goal = eps * max(1., sqrt(dotd(b, b)));
  while (iter < limit && sqrt(dotd(r, r)) > goal) {
    auto q = spmv(a, p);
    double den = dotd(p, q);
    valid(den > 0);
    double alpha = rz / den;
    for (int i = 0; i < n; i++) {
      x[i] += alpha * p[i];
      r[i] -= alpha * q[i];
    }
    iter++;
    z = scale(r);
    double nz = dotd(r, z);
    for (int i = 0; i < n; i++)
      p[i] = z[i] + nz / rz * p[i];
    rz = nz;
  }
  auto err = spmv(a, x);
  for (int i = 0; i < n; i++)
    err[i] -= b[i];
  return {x, iter, sqrt(dotd(err, err))};
}
