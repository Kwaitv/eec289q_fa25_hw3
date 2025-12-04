#ifndef UTIL_H
#define UTIL_H 1

#include <algorithm>
#include <chrono>
#include <utility>

#define PID 924228706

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

float cooling(int64_t t, float init);

pair<int16_t, int16_t> sorted_pair(int16_t a, int16_t b);

#endif
