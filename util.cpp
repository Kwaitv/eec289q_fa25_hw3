#include "util.hpp"
#include <cmath>
#include <iostream>

pair<int16_t, int16_t> sorted_pair(int16_t a, int16_t b) {
  return {max<int16_t>(a, b), min<int16_t>(a, b)};
}

void Timer::reset() { m_beg = Clock::now(); }

double Timer::elapsed() const {
  return chrono::duration_cast<Second>(Clock::now() - m_beg).count();
}


// t ranges from 0 -> 1
float cooling(float t){
  //float val =  exp(-3 * t);
  float val =  1-t;
  //std::cout << t << " " << val << std::endl;
  return val;
}
