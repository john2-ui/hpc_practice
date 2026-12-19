#pragma once
#include "experiment.hpp"

struct Bsr {
  int rows, cols, b;
  V row_ptr{0}, col_idx;
  D values;
  Bsr(const CSR &a, int width) : rows(a.rows), cols(a.cols), b(width) {
    valid(b > 0);
    for (int base = 0; base < rows; base += b) {
      map<int, D> line;
      for (int i = base; i < min(rows, base + b); ++i)
        for (int j = a.ptr[i]; j < a.ptr[i + 1]; j++) {
          auto &v = line[a.col[j] / b];
          if (v.empty())
            v.resize(size_t(b) * b);
          v[(i - base) * b + a.col[j] % b] += a.val[j];
        }
      for (auto &[col, tile] : line) {
        col_idx.push_back(col);
        values.insert(values.end(), tile.begin(), tile.end());
      }
      row_ptr.push_back(int(col_idx.size()));
    }
  }
  D apply(const D &x) const {
    valid(int(x.size()) == cols);
    D y(rows);
    for (int i = 0; i < int(row_ptr.size()) - 1; i++)
      for (int j = row_ptr[i]; j < row_ptr[i + 1]; j++)
        for (int u = 0; u < b && i * b + u < rows; u++)
          for (int v = 0; v < b && col_idx[j] * b + v < cols; v++)
            y[i * b + u] += values[(j * b + u) * b + v] * x[col_idx[j] * b + v];
    return y;
  }
};
pair<D, int> blocks_mv(const CSR &a, const D &x, int b) {
  Bsr op(a, b);
  return {op.apply(x), int(op.values.size())};
}
