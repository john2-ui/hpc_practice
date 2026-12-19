#pragma once
#include "experiment.hpp"
struct Probe {
  string name;
  U check;
  vector<Tick> ns;
};
vector<Probe> explore(int n, U seed) { throw logic_error("TODO P02"); }
