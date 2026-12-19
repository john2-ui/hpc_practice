#pragma once
#include "../11.12/solution.hpp"
enum class Op { Convolve, AddBias, ReLU, GlobalMean, Linear };
struct Layer {
  Op op;
  F weights;
};
struct Network {
  vector<Layer> layers;
  vector<F> slots;
  V assign;
  explicit Network(vector<Layer> spec) : layers(move(spec)) {
    vector<V> parents(1);
    for (int i = 0; i < int(layers.size()); ++i)
      parents.push_back({i});
    auto [which, n] = reuse_slots(parents);
    assign = move(which);
    slots.resize(n);
  }
  F run_graph(const F &x, int mode) {
    slots[assign[0]] = x;
    for (size_t i = 0; i < layers.size(); ++i) {
      auto &src = slots[assign[i]];
      auto &dst = slots[assign[i + 1]];
      const auto &layer = layers[i];
      const F &w = layer.weights;
      switch (layer.op) {
      case Op::Convolve: {
        valid(!w.empty());
        int chosen = mode;
        if (chosen < 0)
          chosen = w.size() >= 64 && src.size() >= 256 ? 2 : 0;
        if (chosen == 0)
          dst = channels({src}, {w}, w.size() - 1);
        else if (chosen == 1)
          dst = lowered({src}, {w}, w.size() - 1);
        else if (chosen == 2)
          dst = spectral(src, w);
        else {
          valid(chosen == 3);
          F window(w.size());
          dst.clear();
          for (int i = 0; i < int(src.size() + w.size() - 1); i++) {
            fill(window.begin(), window.end(), 0);
            for (int j = 0; j < int(w.size()); j++)
              if (i >= j && i - j < int(src.size()))
                window[j] = src[i - j];
            dst.push_back(quant_dot(window, w, 1. / 64, 1. / 64));
          }
        }
        break;
      }
      case Op::AddBias:
        dst = src;
        for (auto &v : dst)
          v += w.at(0);
        break;
      case Op::ReLU:
        dst = src;
        for (auto &v : dst)
          v = max(0.f, v);
        break;
      case Op::GlobalMean:
        valid(!src.empty());
        dst.assign(1, float(accumulate(src.begin(), src.end(), 0.) / src.size()));
        break;
      case Op::Linear:
        valid(src.size() == 1 && w.size() % 2 == 0);
        dst.clear();
        for (size_t j = 0; j < w.size(); j += 2)
          dst.push_back(src[0] * w[j] + w[j + 1]);
        break;
      }
    }
    return slots[assign.back()];
  }
};
