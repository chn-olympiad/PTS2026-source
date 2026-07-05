#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
const int N = 505;
namespace {
int TestCase, n, m, k, p;
set<int> st[N]; bool g[N][N];
}
void init(int c, int t) {TestCase = c;}
void starmap(int N, int M, int K, int P, vector<int> u, vector<int> v) {
  memset(g, 0, sizeof(g)); n = N, m = M, k = K, p = P;
  For(i, 0, m - 1) g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
  if(TestCase >= 5 && TestCase <= 7) {
    For(i, 1, n) st[i].clear();
    For(i, 1, n) For(j, 1, n) if(i != j && !g[i][j]) st[i].emplace(j);
    vector<vector<int> > lis;
    auto operate = [&](vector<int> vec) {
      for(int x within vec) for(int y within vec) if(x != y) {
        if(st[x].count(y)) st[x].erase(y);
        else st[x].emplace(y);
      } lis.emplace_back(vec);
    };
    while(1) {
      bool flg = 0;
      For(i, 1, n) if(st[i].size() >= 2) {
        int x = i, y = *st[i].begin(), z = *next(st[i].begin());
        // cerr << x << ' ' << y << ' ' << z << endl;
        operate({x, y, z}); flg = 1; break;
      } if(!flg) break;
      // For(i, 1, n) cerr << st[i].size() << ' '; cerr << endl;
    } int cnt = 0; For(i, 1, n) cnt += st[i].size(); cnt /= 2;
    // cerr << cnt << endl;
    report(n * (n - 1) / 2 - cnt);
    for(auto vec within lis) invert(vec); return;
  }
}