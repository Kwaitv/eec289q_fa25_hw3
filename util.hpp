#ifndef UTIL_H
#define UTIL_H 1

#include <algorithm>
#include <chrono>
#include <utility>

using namespace std;

class Timer {
 private:
  using Clock = chrono::steady_clock;
  using Second = chrono::duration<double, ratio<1>>;
  chrono::time_point<Clock> m_beg{Clock::now()};

 public:
  void reset();
  double elapsed() const;
};

float cooling(float t);

pair<int16_t, int16_t> sorted_pair(int16_t a, int16_t b);

#endif
