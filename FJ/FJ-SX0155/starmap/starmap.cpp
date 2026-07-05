#include "starmap.h"

void init(int c, int t) {
  return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
  std::vector<int> v) {
    std::vector<int> h;
  bool b[n + 5][n + 5];
  for(int i = 0; i < u.size(); ++i) b[u[i]][v[i]] = b[v[i]][u[i]] = 1;
  for(int i = 1; i <= p; ++i) {
    std::vector<int> g;
    for(int j = 1; j <= k; ++j) g.push_back((i + j) % n + 1);
    int M = m;
    for(auto x : g) {
      for(auto y : g)
        if(x != y) b[x][y] ^= 1, m -= (b[x][y] == 0), m += (b[x][y] == 1);
    }
    if(M > m) {
      h.push_back(0);
      m = M;
      for(auto x : g) {
        for(auto y : g)
        if(x != y) b[x][y] ^= 1;
      }
    } else h.push_back(1);
  }
  report(m);
  for(int i = 0; i < p; ++i) {
    std::vector<int> g;
    for(int j = 1; j <= k; ++j) g.push_back((i + j + 1) % n + 1);
    if(h[i] == 1) invert(g);
  }
}
