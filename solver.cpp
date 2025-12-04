#include "util.hpp"
#include <random>

// util functions
pair<int16_t, int16_t> sorted_pair(int16_t a, int16_t b){
  return { max<int16_t> (a, b), min<int16_t> (a, b) };
}

// timer methods
void Timer::reset(){ 
  m_beg = Clock::now();
}

double Timer::elapsed() const{
  return chrono::duration_cast<Second>(Clock::now() - m_beg).count();
}

// Graph methods
Graph::Graph(int16_t n){
  size = n;
  base = 1e-2;
  adj_mat = vector<vector<int16_t>> (n, vector<int16_t>(n));
  default_random_engine gen;
  uniform_int_distribution<int16_t> fp(0, 1e4);
  fp(gen);
  for (int i = 0; i < n; i++){
    for (int j = 0; j < i; j++) adj_mat[i][j] = fp(gen);
  }
}

Graph::Graph(const char *filename){
  ifstream graphfile(filename);
  string line;

  int32_t line_ct = 0; 
  while (getline(graphfile, line)){
    switch(line_ct) {
      case 0: // 1st line of # of nodes
        size = atoi(line.c_str());
        adj_mat = vector<vector<int16_t>>(size, vector<int16_t>(size));
        break;
      case 1: // no-op on columns
        break;
      case 2: // special case to get precision of weights
        base = pown(10, line.length() - line.find_first_of('.') - 1);
      default: // default case on all edge specifications
        {
          int16_t v1 = atoi(line.c_str()),
                  v2 = atoi(line.substr(line.find_first_of(" ")+1).c_str()),
                  weight = base*atof(line.substr(line.find_last_of(" ")+1).c_str());
          adj_mat[v1][v2] = weight;
        }
        break;
    }
    line_ct++;
  }
}

void Graph::print_adj() const {
  for(int16_t i = 0; i < size; i++) {
    for(int16_t j = 0; j < size; j++) cout << adj_mat[i][j] << "\t";
    cout << endl;
  }
}

// TSP path methods

// random initializer
TSP_Path::TSP_Path(Graph &G){
  length = G.size;
  sequence = vector<int16_t>(length);
  log = vector<int16_t>();

  for(size_t i = 0; i < sequence.size(); i++) sequence[i] = i;

  random_device rd;
  mt19937 g(rd());
  shuffle(sequence.begin(), sequence.end(), g);

  cost = 0;
  for(size_t i = 0; i < sequence.size() - 1; i++) {
    pair<int16_t, int16_t> pair = sorted_pair(sequence[i], sequence[i+1]);
    cost += (int64_t) G.adj_mat[pair.first][pair.second];
  }

  {
    pair<int16_t, int16_t> pair = sorted_pair(sequence[0], sequence[length-1]);
    cost += (int64_t) G.adj_mat[pair.first][pair.second];
  }

}

// initialize from initial vector (dubious on this)
TSP_Path::TSP_Path(vector<int16_t> &init, Graph G){
  length = G.size;
  log = vector<int16_t>();
  sequence = init; 
}

void TSP_Path::print_seq() const {
  for(int i = 0; i < length; i++) cout << sequence[i] << " ";
  cout << endl ;
}


int64_t TSP_Path::actual_cost(const Graph &G){
  int64_t cost = 0;
  for(size_t i = 0; i < sequence.size() - 1; i++) {
    pair<int16_t, int16_t> pair = sorted_pair(sequence[i], 
                                              sequence[i+1]);
    cost += (int64_t) G.adj_mat[pair.first][pair.second];
  }

  {
    pair<int16_t, int16_t> pair = sorted_pair(sequence[0], 
                                              sequence[length-1]);
    cost += (int64_t) G.adj_mat[pair.first][pair.second];
  }

  return cost;
}

// TSP Solver methods
TSP_Solver::TSP_Solver(Type s_type, int64_t val){
  this->s_type = s_type;
  this->bound = val;
}

void TSP_Solver::run_solver(TSP_Path &path, const string &run_name, const Graph &G){
  cout << "Starting Solver run: " << run_name << endl;

  path.print_seq();
  cout << "initial path cost: " << path.cost << endl << endl;

  //G.print_adj();

  default_random_engine gen;
  uniform_int_distribution<int16_t> fp(0, G.size-1);

  enum IDX_CASES{NONE, FIRST, LAST2, LAST, ABORT};

  for (int i = 0; i < bound; i++){
    int16_t idx = fp(gen);
    IDX_CASES idx_c = 
      (idx == 0) ? FIRST : 
      (idx == G.size-1) ? LAST : 
      (idx == G.size-2) ? LAST2 : 
      NONE;

    int64_t old_cost = path.cost;

    { // remove old edges
      pair<int16_t, int16_t> upper, lower;
      switch(idx_c){
        case FIRST:
          upper = sorted_pair(path.sequence[idx+1], path.sequence[idx+2]);
          lower = sorted_pair(path.sequence[idx], path.sequence[G.size-1]);
          break;
        case LAST: 
          upper = sorted_pair(path.sequence[0], path.sequence[1]);
          lower = sorted_pair(path.sequence[idx-1], path.sequence[idx]);
          break;
        case LAST2: 
          upper = sorted_pair(path.sequence[G.size-1], path.sequence[0]);
          lower = sorted_pair(path.sequence[idx-1], path.sequence[idx]);
          break;
        default: 
          upper = sorted_pair(path.sequence[idx+1], path.sequence[idx+2]);
          lower = sorted_pair(path.sequence[idx-1], path.sequence[idx]);
          break;
      }
      path.cost -= G.adj_mat[upper.first][upper.second] 
                 + G.adj_mat[lower.first][lower.second];
    }

    { // add in new edges
      pair<int16_t, int16_t> upper, lower;
      switch(idx_c){
        case FIRST:
          upper = sorted_pair(path.sequence[idx], path.sequence[idx+2]);
          lower = sorted_pair(path.sequence[idx+1], path.sequence[G.size-1]);
          break;
        case LAST: 
          upper = sorted_pair(path.sequence[idx], path.sequence[1]);
          lower = sorted_pair(path.sequence[idx-1], path.sequence[0]);
          break;
        case LAST2: 
          upper = sorted_pair(path.sequence[idx], path.sequence[0]);
          lower = sorted_pair(path.sequence[idx-1], path.sequence[idx+1]);
          break;
        default: 
          upper = sorted_pair(path.sequence[idx], path.sequence[idx+2]);
          lower = sorted_pair(path.sequence[idx-1], path.sequence[idx+1]);
          break;
      }
      path.cost += G.adj_mat[upper.first][upper.second] 
                 + G.adj_mat[lower.first][lower.second];
    }


    // mcmc check
    /*
    if (path.cost > old_cost && tempurature_check) {
      accept
    } else {
      idx_c = ABORT;
      path.cost = old_cost;
    }
    */

    // node swapping 
    switch(idx_c){
      case LAST: { // cost and swapping is special
        int16_t temp = path.sequence[idx];
        path.sequence[idx] = path.sequence[0];
        path.sequence[0] = temp;
        } break;
      case ABORT:
        break;
      default: {
        int16_t temp = path.sequence[idx];
        path.sequence[idx] = path.sequence[idx+1];
        path.sequence[idx+1] = temp;
      }
    }
  }

  path.print_seq();
  cout << "final path cost: " << path.cost << endl << endl;
}
