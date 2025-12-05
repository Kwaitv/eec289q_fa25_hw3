#ifndef SOLVER_H
#define SOLVER_H 1

#define DEBUG 1

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <set>
#include <stdfloat>
#include <string>
#include <vector>

#include "util.hpp"

using namespace std;

class Graph {
 private:
  int64_t mst_cost(); // prim's alg
 public:
  int16_t size;
  int64_t min_cost;
  float_t base;
  vector<vector<int16_t>> adj_mat;

  Graph(const char* filename);
  Graph(int16_t n);
  void print_adj() const;
};

class TSP_Path {
 private:
  void mst_init(const Graph &G);
  void nn_init(const Graph &G);
  void rand_init();

 public:
  enum init_t { RAND, MST, NEARN };
  int16_t length;
  int64_t cost;
  vector<int16_t> sequence;
  vector<int16_t> log;

  TSP_Path(init_t init, const Graph& G);
  TSP_Path(vector<int16_t>& init, const Graph& G);
  void serialize(const char* filename);
  void print_seq() const;
  int64_t actual_cost(const Graph& G);
  string to_string();
};

class TSP_Solver {
 public:
  enum Type { ITER, RUNTIME };

  int64_t bound;
  int64_t virt_bound;
  Type s_type;

  TSP_Solver(Type s_type, int64_t val);
  void run_solver(TSP_Path& path, const Graph& G);
};

#endif
