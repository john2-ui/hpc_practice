#pragma once
#include "experiment.hpp"

V queued(int p, const V &jobs, int fail) {
  valid(p > 0);
  deque<int> q;
  mutex mu;
  condition_variable cv;
  bool stop = false;
  V out(jobs.size());
  exception_ptr e;
  vector<jthread> ts;
  for (int t = 0; t < p; t++)
    ts.emplace_back([&] {
      while (true) {
        int i;
        {
          unique_lock l(mu);
          cv.wait(l, [&] { return stop || !q.empty(); });
          if (q.empty())
            return;
          i = q.front();
          q.pop_front();
        }
        try {
          if (i == fail)
            throw invalid_argument("job");
          out[i] = jobs[i] * jobs[i];
        } catch (...) {
          lock_guard l(mu);
          if (!e)
            e = current_exception();
        }
      }
    });
  for (int i = 0; i < int(jobs.size()); i++) {
    {
      lock_guard l(mu);
      q.push_back(i);
    }
    cv.notify_one();
  }
  {
    lock_guard l(mu);
    stop = true;
  }
  cv.notify_all();
  ts.clear();
  if (e)
    rethrow_exception(e);
  return out;
}
