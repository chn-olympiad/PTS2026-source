#include "starmap.h"

void init (int c, int t) {
  return ;
}

const int kN = 505;
std::vector<int> e[kN];

void starmap (int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {  
  for (int i = 0; i < m; ++i) {
    e[u[i]].push_back (v[i]);
    e[v[i]].push_back (u[i]);
  }
  
}