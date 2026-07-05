#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int N = 500 + 5;
void init(int task, int tests) {

}
int n, m, k, p;
int adj[N][N];
int id[N][N];
// bitset<268435456> vis;

void starmap(int _n, int _m, int _k, int _p, vector<int> U, vector<int> V) {
  n = _n, m = _m, k = _k, p = _p;
  // ?
}
// g++ -o T starmap.cpp grader.cpp -O2 -std=c++14 -fsanitize=undefined,address