#pragma once
#include "../11.07/solution.hpp"
#include "../11.08/solution.hpp"
#include "../11.04/solution.hpp"
#include "../11.11/solution.hpp"
#include "network.hpp"
F inference(const F &x, const F &h, int mode) {
  valid(!x.empty() && !h.empty());
  Network model({{Op::Convolve, h},
                 {Op::AddBias, {.25f}},
                 {Op::ReLU, {}},
                 {Op::GlobalMean, {}},
                 {Op::Linear, {1, 0, -2, 1}}});
  return model.run_graph(x, mode);
}
