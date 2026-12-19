#pragma once
#include "experiment.hpp"

// One owner submits a batch at a time. Workers never block waiting for a child.
class Runtime {
  struct Task {
    int id;
    function<void(int)> run;
  };
  mutex mu;
  condition_variable ready, done;
  vector<deque<Task>> queues;
  vector<jthread> team;
  int queued = 0, active = 0;
  bool closed = false;
  exception_ptr failure;
  bool allow_steal;
  struct Trace {
    int id, worker;
    Tick begin, end;
    bool stolen;
  };
  vector<Trace> events;

  void worker(int t) {
    unique_lock lock(mu);
    for (;;) {
      ready.wait(lock,
                 [&] { return closed || (allow_steal ? queued > 0 : !queues[t].empty()); });
      if (closed)
        return;
      int owner = t;
      while (queues[owner].empty())
        owner = (owner + 1) % int(queues.size());
      auto &q = queues[owner];
      bool steal = owner != t;
      auto job = steal ? move(q.front()) : move(q.back());
      if (steal)
        q.pop_front();
      else
        q.pop_back();
      --queued;
      ++active;
      lock.unlock();
      Tick begin = now_ns();
      exception_ptr problem;
      try {
        job.run(job.id);
      } catch (...) {
        problem = current_exception();
      }
      Tick end = now_ns();
      lock.lock();
      events.push_back({job.id, t, begin, end, steal});
      if (problem && !failure) {
        failure = problem;
        for (auto &v : queues)
          v.clear();
        queued = 0;
      }
      --active;
      if (!queued && !active)
        done.notify_all();
    }
  }

public:
  explicit Runtime(int n, bool steal = true) : queues(n), allow_steal(steal) {
    valid(n > 0);
    try {
      for (int i = 0; i < n; ++i)
        team.emplace_back([this, i] { worker(i); });
    } catch (...) {
      shutdown();
      throw;
    }
  }
  void shutdown() {
    {
      lock_guard lock(mu);
      closed = true;
    }
    ready.notify_all();
    team.clear();
  }
  ~Runtime() { shutdown(); }
  void batch(const V &ids, function<void(int)> f) {
    unique_lock lock(mu);
    valid(!closed);
    failure = {};
    for (int i : ids) {
      queues[i % queues.size()].push_back({i, f});
      ++queued;
    }
    ready.notify_all();
    done.wait(lock, [&] { return !active && !queued; });
    if (failure)
      rethrow_exception(failure);
  }
  double reduce(const D &v) {
    D partial(queues.size());
    batch(seq(int(queues.size())), [&](int t) {
      auto n = partial.size();
      partial[t] =
          accumulate(v.begin() + v.size() * t / n, v.begin() + v.size() * (t + 1) / n, 0.);
    });
    return accumulate(partial.begin(), partial.end(), 0.);
  }
  void dump(ostream &out) {
    for (auto e : events)
      out << "task," << e.id << "," << e.worker << "," << e.begin << "," << e.end << ","
          << e.stolen << '\n';
  }
};
