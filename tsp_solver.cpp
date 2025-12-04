#include <iostream>
#include "solver.hpp"

string strip_path(const char* arg){
  string name = string(arg);
  return name.substr(name.find_last_of("/")+1);
}

string strip_ext(const char* arg){
  string name = string(arg);
  return name.substr(0, name.find_last_of("."));
}

int main(int argc, char **argv){
  if (argc < 2){
    std::cout << "usage: " << strip_path(argv[0]) << " [edge file] [optional output name]"<< endl;
    return 0;
  }
  string run_name = string(
                      (argc > 2) ? argv[2] : 
                      strip_ext(strip_path(argv[1]).c_str()));

      Graph G(argv[1]);
  TSP_Path path(G);
  TSP_Solver solver(TSP_Solver::RUNTIME, 60);

  solver.run_solver(path, run_name,G);


}
