#include "solver.hpp"

// int argc, char **argv
int main() {
  Timer t;

  for (int i = 10; i < 1e5; i *= 10) {
    t.reset();
    Graph G(i);
    // cout << "n: " << i << ", runtime: " << t.elapsed() << " seconds" << endl;

    if (i == 10 && 0) {
      TSP_Path path(TSP_Path::RAND, G);
      TSP_Solver solver(TSP_Solver::ITER, 1e5);
      solver.run_solver(path, G);
    }
  }

  string Gs[] = {"TSP_1000_euclidianDistance.txt",
                 "TSP_1000_randomDistance.txt"};
  string path = "./Graphs for HW 3/";

  if (1) {
    t.reset();
    Graph G_euclid((path + Gs[0]).c_str());
    cout << Gs[0] << "\t" << t.elapsed() << " seconds" << endl;

    TSP_Path tsp_path(TSP_Path::RAND, G_euclid);

    //TSP_Solver solver(TSP_Solver::ITER, 1e4);
    TSP_Solver solver(TSP_Solver::RUNTIME, 10);

    t.reset();
    solver.run_solver(tsp_path, G_euclid);
    cout << "final cost: " << tsp_path.cost << " seconds" << endl;
    cout << "runtime: " << t.elapsed() << " seconds" << endl;
    cout << "iterations:" << solver.virt_bound << endl;
    cout << "bound:" << solver.bound << endl;
  }

  if (0) {
    t.reset();
    Graph G_random((path + Gs[1]).c_str());
    cout << Gs[1] << "\t" << t.elapsed() << " seconds" << endl;
    t.reset();
  }

  return 0;
}
