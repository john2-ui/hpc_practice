#include "../P09/solution.hpp"

// Policies 0..3 form a 2 x 2 ablation. Time includes packing, thread creation and output
// allocation.
F trial(const F &a, const F &b, int m, int k, int n, int version) {
  int p = version & 1 ? 2 : 1;
  F c(m * n);
  if (version < 2) {
    auto rows = [&](int t) {
      for (int i = m * t / p; i < m * (t + 1) / p; i++)
        for (int v = 0; v < k; v++)
          for (int j = 0; j < n; j++)
            c[i * n + j] += a[i * k + v] * b[v * n + j];
    };
    if (p == 1)
      rows(0);
    else
      workers(p, rows);
  } else {
    RightPanels panel(b, k, n);
    auto rows = [&](int t) { packed_rows(a, panel, c, m * t / p, m * (t + 1) / p); };
    if (p == 1)
      rows(0);
    else
      workers(p, rows);
  }
  return c;
}

int main(int argc, char **argv) {
  if (argc != 3)
    return 2;
  string split = argv[1];
  bool train = split == "dev";
  if (!train && split != "holdout")
    return 2;
  mt19937 gen(stoul(argv[2]));
  vector<array<int, 3>> shapes =
      train
          ? vector<array<int, 3>>{{16, 31, 29}, {64, 128, 64}, {96, 128, 192}, {192, 128, 192}}
          : vector<array<int, 3>>{
                {11, 61, 127}, {63, 65, 95}, {127, 128, 129}, {193, 191, 125}};
  cout << "split,m,k,n,round,position,variant,time_ns,max_error\n";
  for (auto [m, k, n] : shapes) {
    F a = signal(m * k), b = signal(k * n);
    shuffle(a.begin(), a.end(), gen);
    auto g = gold_mm(a, b, m, k, n);
    V order = seq(4);
    for (int round = -1; round < 21; round++) {
      shuffle(order.begin(), order.end(), gen);
      int position = 0;
      for (int v : order) {
        auto t = now_ns();
        auto y = trial(a, b, m, k, n, v);
        escape_value(y);
        auto dt = now_ns() - t;
        CHECK(y.size() == g.size());
        double e = 0;
        for (size_t i = 0; i < y.size(); i++) {
          CHECK(isfinite(y[i]));
          e = max(e, abs(double(y[i]) - g[i]));
        }
        CHECK(e <= 1e-4);
        if (round >= 0)
          cout << split << "," << m << "," << k << "," << n << "," << round << "," << position++
               << "," << v << "," << dt << "," << e << "\n";
      }
    }
  }
}
