#include "solver.hpp"

Graph::Graph(int16_t n) {  // random init
  size = n;
  base = 1e-2;
  adj_mat = vector<vector<int16_t>>(n, vector<int16_t>(n));
  default_random_engine gen;
  uniform_int_distribution<int16_t> fp(0, 1e4);
  fp(gen);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < i; j++) adj_mat[i][j] = fp(gen);
  }
}

Graph::Graph(const char* filename) {  // file init
  ifstream graphfile(filename);
  string line;

  int32_t line_ct = 0;
  while (getline(graphfile, line)) {
    switch (line_ct) {
      case 0:  // 1st line of # of nodes
        size = atoi(line.c_str());
        adj_mat = vector<vector<int16_t>>(size, vector<int16_t>(size));
        break;
      case 1:  // noop on columns
        break;
      case 2:  // special case to get precision of weights
        base = pown(10, line.length() - line.find_first_of('.') - 1);
      default:  // default case on all edge specifications
      {
        int16_t v1 = atoi(line.c_str()),
                v2 = atoi(line.substr(line.find_first_of(" ") + 1).c_str()),
                weight = base *
                         atof(line.substr(line.find_last_of(" ") + 1).c_str());
        adj_mat[v2 - 1][v1 - 1] = weight;
      } break;
    }
    line_ct++;
  }
}

void Graph::print_adj() const {
  for (int16_t i = 0; i < size; i++) {
    for (int16_t j = 0; j < size; j++) cout << adj_mat[i][j] << "\t";
    cout << endl;
  }
}

TSP_Path::TSP_Path(init_t init, const Graph& G) {  // random initializer
  length = G.size;
  sequence = vector<int16_t>(length);
  log = vector<int16_t>();

  switch (init) {
    case MST:
    case NEARN:
    case RAND:
    default:
      rand_init();
  }

  cost = actual_cost(G);
}

// TODO
void TSP_Path::mst_init() {
  for (size_t i = 0; i < sequence.size(); i++) sequence[i] = i;
}

// TODO
void TSP_Path::nn_init() {
  set<int16_t> visited{};
  vector<int16_t> neighbs(length);
  for (size_t i = 0; i < sequence.size(); i++) {
  }
}

void TSP_Path::rand_init() {
  for (size_t i = 0; i < sequence.size(); i++) sequence[i] = i;

  random_device rd;
  mt19937 g(rd());
  shuffle(sequence.begin(), sequence.end(), g);
}

// initialize from initial vector (dubious on this)
TSP_Path::TSP_Path(vector<int16_t>& init, const Graph& G) {
  length = G.size;
  log = vector<int16_t>();
  sequence = init;
  cost = actual_cost(G);
}

void TSP_Path::print_seq() const {
  for (int i = 0; i < length; i++) cout << sequence[i] << " ";
  cout << endl;
}

int64_t TSP_Path::actual_cost(const Graph& G) {
  int64_t cost = 0;
  for (size_t i = 0; i < sequence.size() - 1; i++) {
    pair<int16_t, int16_t> pair = sorted_pair(sequence[i], sequence[i + 1]);
    cost += (int64_t)G.adj_mat[pair.first][pair.second];
  }

  {
    pair<int16_t, int16_t> pair =
        sorted_pair(sequence[0], sequence[length - 1]);
    cost += (int64_t)G.adj_mat[pair.first][pair.second];
  }

  return cost;
}

TSP_Solver::TSP_Solver(Type s_type, int64_t val) {
  this->s_type = s_type;
  this->bound = val;
  this->virt_bound = 1 << 20;
}

void TSP_Solver::run_solver(TSP_Path& path, const Graph& G) {
  default_random_engine gen;
  uniform_int_distribution<int16_t> fp(0, G.size - 1);
  uniform_real_distribution<float> entro(0, 1);

  enum IDX_CASES { NONE, FIRST, LAST2, LAST, ABORT };

  // instantiate a timer
  Timer t;

  if (s_type == ITER) virt_bound = bound;

  t.reset();

  for (int i = 0; i < virt_bound; i++) {
    int16_t idx = fp(gen);
    IDX_CASES idx_c = (idx == 0)            ? FIRST
                      : (idx == G.size - 1) ? LAST
                      : (idx == G.size - 2) ? LAST2
                                            : NONE;

    const int check = 15;
    if (s_type == RUNTIME && i == 1 << check) virt_bound = (1 << (check + 2)) * (double) bound / t.elapsed();

    if ((i & 0xfff) != 0) {
      if (s_type == RUNTIME && t.elapsed() > bound) return;
    }

    int64_t old_cost = path.cost;

    {  // remove old edges
      pair<int16_t, int16_t> upper, lower;
      switch (idx_c) {
        case FIRST:
          upper = sorted_pair(path.sequence[idx + 1], path.sequence[idx + 2]);
          lower = sorted_pair(path.sequence[idx], path.sequence[G.size - 1]);
          break;
        case LAST:
          upper = sorted_pair(path.sequence[0], path.sequence[1]);
          lower = sorted_pair(path.sequence[idx - 1], path.sequence[idx]);
          break;
        case LAST2:
          upper = sorted_pair(path.sequence[G.size - 1], path.sequence[0]);
          lower = sorted_pair(path.sequence[idx - 1], path.sequence[idx]);
          break;
        default:
          upper = sorted_pair(path.sequence[idx + 1], path.sequence[idx + 2]);
          lower = sorted_pair(path.sequence[idx - 1], path.sequence[idx]);
          break;
      }
      path.cost -= G.adj_mat[upper.first][upper.second] +
                   G.adj_mat[lower.first][lower.second];
    }

    {  // add in new edges
      pair<int16_t, int16_t> upper, lower;
      switch (idx_c) {
        case FIRST:
          upper = sorted_pair(path.sequence[idx], path.sequence[idx + 2]);
          lower =
              sorted_pair(path.sequence[idx + 1], path.sequence[G.size - 1]);
          break;
        case LAST:
          upper = sorted_pair(path.sequence[idx], path.sequence[1]);
          lower = sorted_pair(path.sequence[idx - 1], path.sequence[0]);
          break;
        case LAST2:
          upper = sorted_pair(path.sequence[idx], path.sequence[0]);
          lower = sorted_pair(path.sequence[idx - 1], path.sequence[idx + 1]);
          break;
        default:
          upper = sorted_pair(path.sequence[idx], path.sequence[idx + 2]);
          lower = sorted_pair(path.sequence[idx - 1], path.sequence[idx + 1]);
          break;
      }
      path.cost += G.adj_mat[upper.first][upper.second] +
                   G.adj_mat[lower.first][lower.second];
    }

    // mcmc check
    if (path.cost > old_cost && entro(gen) > cooling((float) i / (float) virt_bound)) {
      idx_c = ABORT;
      path.cost = old_cost;
    }

    // node swapping
    switch (idx_c) {
      case LAST: {  // cost and swapping is special
        int16_t temp = path.sequence[idx];
        path.sequence[idx] = path.sequence[0];
        path.sequence[0] = temp;
      } break;
      case ABORT:
        break;
      default: {
        int16_t temp = path.sequence[idx];
        path.sequence[idx] = path.sequence[idx + 1];
        path.sequence[idx + 1] = temp;
      }
    }
  }
}
