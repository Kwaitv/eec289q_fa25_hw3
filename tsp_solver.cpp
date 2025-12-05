#include <iostream>

#include "solver.hpp"


int main() {
  string Gs[] = {"TSP_1000_euclidianDistance.txt",
                 "TSP_1000_randomDistance.txt"};
  string names[] = {"Euclid", "Random"};
  string path = "./Graphs for HW 3/";
  Timer t;

  for (int i = 0; i < 2; i++){
    t.reset();
    Graph G((path + Gs[i]).c_str());
    TSP_Path path(TSP_Path::RAND, G);
    TSP_Solver solver(TSP_Solver::RUNTIME, 10);
    cout << "Starting Solver: " << names[i] << endl;
    cout << "initial cost: " << (float) path.cost / (float) G.base << endl;
    solver.run_solver(path, G);
    cout << "runtime: " << t.elapsed() << " seconds" << endl;
    cout << "final cost: " << (float) path.cost / (float) G.base << endl;
    cout << "iterations: " << solver.virt_bound << endl << endl;
  }
}
