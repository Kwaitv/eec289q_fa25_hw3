#include <fstream>
#include <iostream>

#include "solver.hpp"

#define BOUND 60
#define SOL_FILE "solution_924228706.txt"

int main() {
  string Gs[] = {"TSP_1000_euclidianDistance.txt",
                 "TSP_1000_randomDistance.txt"};
  string names[] = {"Euclid", "Random"};
  string path = "./Graphs for HW 3/";
  Timer t;

  ofstream outfile(SOL_FILE);
  if (!outfile.is_open()){
    std::cerr << "Error: Could not open " << SOL_FILE << " for writing." << std::endl;
  }

  for (int i = 0; i < 2; i++){
    t.reset();
    Graph G((path + Gs[i]).c_str());
    TSP_Path path(TSP_Path::NEARN, G);
    TSP_Path initial_path(TSP_Path::NEARN, G);
    TSP_Solver solver(TSP_Solver::RUNTIME, BOUND);
    cout << "Starting Solver: " << names[i] << endl;
    int64_t initial = (float) path.cost / G.base;
    cout << "initial cost: " << initial << endl;
    solver.run_solver(path, G);
    cout << "runtime: " << t.elapsed() << " seconds" << endl;
    int64_t last = (float) path.cost / G.base;
    cout << "final cost: " << last << endl;
    cout << ((last > initial) ? "fail" : "pass") << endl;
    outfile << ((last < initial) ? path.to_string() : initial_path.to_string()) << endl;
  }
  outfile.close();

  return 0;
}
