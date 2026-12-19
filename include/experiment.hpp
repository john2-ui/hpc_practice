#pragma once
#include "common.hpp"
#include <arm_neon.h>
#include <atomic>
#include <bit>
#include <climits>
#include <cstdio>
#include <cerrno>
#include <condition_variable>
#include <complex>
#include <cstring>
#include <deque>
#include <fstream>
#include <future>
#include <list>
#include <mutex>
#include <queue>
#include <set>
#include <span>
#include <thread>
#include <tuple>
#include <unordered_map>
#include <sys/resource.h>
#include <sys/mman.h>
#include <unistd.h>
#include <pthread.h>
#ifdef __APPLE__
#include <mach/mach.h>
#include <sys/sysctl.h>
#include <os/signpost.h>
#include <Accelerate/Accelerate.h>
#else
#include <dlfcn.h>
#include <sys/auxv.h>
#include <asm/hwcap.h>
#include <linux/perf_event.h>
#include <sys/syscall.h>
#include <sys/ioctl.h>
#endif
#ifdef _OPENMP
#include <omp.h>
#endif
#ifdef HPC_MPI
#include <mpi.h>
#endif

using namespace std;
using V = vector<int>;
using W = vector<U>;
using F = vector<float>;
using D = vector<double>;
using Z = complex<double>;
using Spectrum = vector<Z>;
using Mat = vector<F>;
constexpr double pi_hpc = 3.14159265358979323846;
inline void valid(bool ok) {
  if (!ok)
    throw invalid_argument("outside contract");
}
inline V seq(int n) {
  V v(n);
  iota(v.begin(), v.end(), 0);
  return v;
}
inline V shuffled(int n) {
  auto v = seq(n);
  mt19937 gen(324);
  shuffle(v.begin(), v.end(), gen);
  return v;
}
inline F signal(int n) {
  F x(n);
  for (int i = 0; i < n; i++)
    x[i] = float((i * 13 + 2) % 23 - 11) / 8;
  return x;
}
inline bool near(double a, double b, double eps = 1e-5) {
  return isfinite(a) && isfinite(b) && abs(a - b) <= eps * (1 + abs(b));
}
template <class T, class S>
bool same(const vector<T> &a, const vector<S> &b, double eps = 1e-5) {
  if (a.size() != b.size())
    return false;
  for (size_t i = 0; i < a.size(); i++)
    if (!(abs(a[i] - b[i]) <= eps * (1 + abs(b[i]))))
      return false;
  return true;
}
template <class T> inline void escape_value(const T &v) {
  asm volatile("" ::"g"(&v) : "memory");
}
template <class Fn> double sample(string label, Fn fn, int rounds = 7) {
  D ns;
  for (int i = -1; i < rounds; ++i) {
    asm volatile("" ::: "memory");
    auto t = now_ns();
    auto value = fn();
    escape_value(value);
    auto d = now_ns() - t;
    if (i >= 0)
      ns.push_back(double(d));
  }
  cout << "SAMPLE," << label;
  for (auto x : ns)
    cout << ',' << fixed << setprecision(0) << x;
  sort(ns.begin(), ns.end());
  cout << ",median_ns=" << ns[ns.size() / 2] << defaultfloat << setprecision(9) << '\n';
  return ns[ns.size() / 2];
}
template <class Fn> void workers(int count, Fn fn) {
  valid(count > 0);
  vector<jthread> jobs;
  for (int t = 0; t < count; t++)
    jobs.emplace_back([&, t] { fn(t); });
}
inline F gold_mm(const F &a, const F &b, int m, int k, int n) {
  F c(m * n);
  for (int i = 0; i < m; i++)
    for (int j = 0; j < n; j++) {
      double s = 0;
      for (int p = 0; p < k; p++)
        s += double(a[i * k + p]) * b[p * n + j];
      c[i * n + j] = float(s);
    }
  return c;
}
struct CSR {
  int rows, cols;
  V ptr, col;
  D val;
};
struct Entry {
  int r, c;
  double v;
};
inline D gold_mv(const CSR &a, const D &x) {
  D y(a.rows);
  for (int i = 0; i < a.rows; i++)
    for (int p = a.ptr[i]; p < a.ptr[i + 1]; p++)
      y[i] += a.val[p] * x[a.col[p]];
  return y;
}
inline CSR banded(int n) {
  CSR a{n, n, {0}, {}, {}};
  for (int i = 0; i < n; i++) {
    for (int j = max(0, i - 1); j <= min(n - 1, i + 1); j++) {
      a.col.push_back(j);
      a.val.push_back(i == j ? 4 : -1);
    }
    a.ptr.push_back(a.col.size());
  }
  return a;
}
inline double dotd(const D &a, const D &b) {
  return inner_product(a.begin(), a.end(), b.begin(), 0.0);
}
inline F direct_conv(const F &x, const F &h) {
  if (x.empty() || h.empty())
    return {};
  F out(x.size() + h.size() - 1);
  for (size_t i = 0; i < x.size(); i++)
    for (size_t j = 0; j < h.size(); j++)
      out[i + j] += x[i] * h[j];
  return out;
}
#ifdef HPC_MPI
inline int rank_id() {
  int r;
  MPI_Comm_rank(MPI_COMM_WORLD, &r);
  return r;
}
inline int ranks() {
  int p;
  MPI_Comm_size(MPI_COMM_WORLD, &p);
  return p;
}
inline double slowest(double t) {
  double m;
  MPI_Allreduce(&t, &m, 1, MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
  return m;
}
#endif
