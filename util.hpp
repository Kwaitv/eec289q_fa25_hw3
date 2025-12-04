#ifndef UTIL_H
#define UTIL_H 1

#define DEBUG 1

#include <cmath>
#include <cstdint>
#include <fstream>
#include <algorithm>
#include <set>
#include <string>
#include <random>
#include <cstdlib>
#include <stdfloat>
#include <vector>
#include <chrono>
#include <string>
#include <iostream>
#include <cstdint>
#include <cstdlib>

using namespace std;

class Timer {
  private:
    using Clock = chrono::steady_clock;
    using Second = chrono::duration<double, ratio<1>>;
    chrono::time_point<Clock> m_beg {Clock::now()};
  public:
    void reset();
    double elapsed() const;
};

class Graph {
  public:
    int16_t size;
    float_t base;
    vector<vector<int16_t>> adj_mat;
    
    Graph(const char *filename);
    Graph(int16_t n);
    void print_adj() const;
};

class TSP_Path{
  public:
  int16_t length;
  int64_t cost;
  vector<int16_t> sequence;
  vector<int16_t> log;

  TSP_Path(Graph &G);
  TSP_Path(vector<int16_t> &init, Graph G);
  void serialize(const char *filename);
  void print_seq() const;
  int64_t actual_cost(const Graph &G);
};

class TSP_Solver{
  public: 
    enum Type {
      ITER,
      RUNTIMEi
    };

    int64_t bound;
    Type s_type;

    TSP_Solver(Type s_type, int64_t val);
    void run_solver(TSP_Path &path, const string &run_name, const Graph &G); 
};


float cooling(int64_t t, float init); 

#endif
