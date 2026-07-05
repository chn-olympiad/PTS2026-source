#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

const int kN = 18, kS = kN * (kN - 1) / 2 + 1;

int n, k, e[kS][kS], ie[kS];
vector<int> el[kS];

int main() {
  freopen("tab.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  cin >> n >> k;
  for (int i = 0; i < (1 << n); ++i) {
    if (__builtin_popcount(i) == k) {
      int c = 0;
      for (int j = 0; j < n; ++j) {
        for (int k = j + 1; k < n; ++k) {
          ie[++c] = (i >> j & 1) & (i >> k & 1);
        }
      }
      vector<int> cl{i};
      for (int j = c; j >= 1; --j) {
        if (ie[j]) {
          if (!e[j][j]) {
            copy_n(ie + 1, c, e[j] + 1), el[j] = cl;
            break;
          }
          for (int k = 1; k <= c; ++k) {
            ie[k] ^= e[j][k];
          }
          for (int u : el[j]) {
            auto p = find(cl.begin(), cl.end(), u);
            if (p == cl.end()) {
              cl.push_back(u);
            } else {
              cl.erase(p);
            }
          }
        }
      }
    }
  }
  int m = n * (n - 1) / 2;
  for (int i = 1; i <= m; ++i) {
    for (int j = 1; j <= m; ++j) {
      cout << e[i][j] << ' ';
    }
    cout << ": ";
    for (int j : el[i]) {
      for (int u = 0, l = 0; u < n; ++u) {
        if (j >> u & 1) {
          cout << u + 1;
          if (++l != k) {
            cout << ',';
          }
        }
      }
      cout << ' ';
    }
    cout << '\n';
    for (int j = i + 1; j <= m; ++j) {
      if (e[j][i]) {
        for (int k = 1; k <= m; ++k) {
          e[j][k] ^= e[i][k];
        }
        for (int u : el[i]) {
          auto p = find(el[j].begin(), el[j].end(), u);
          if (p == el[j].end()) {
            el[j].push_back(u);
          } else {
            el[j].erase(p);
          }
        }
      }
    }
  }
  return 0;
}