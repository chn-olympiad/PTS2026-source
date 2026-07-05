#include <random>
#include <chrono>
#include <queue>
#include <algorithm>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

#ifdef LOCAL_IO
#include <iostream>
#else
#include <fstream>
const string FILENAME = "industry";
ifstream cin(FILENAME + ".in");
ofstream cout(FILENAME + ".out");
#endif

const int kN = 1e5 + 1;

int tid, n, q;
vector<int> e[kN];

struct Solver {
  virtual void main() = 0;
};
struct SubA : Solver {
  int rt;
  int F(int x, int y) {
    if (x == rt) {
      return y == rt ? 1 : 2;
    }
    return y == x ? 1 : y == rt ? 2 : 3;
  }
  vector<int> P(int x, int y) {
    if (x == y) {
      return {x};
    }
    if (x == rt || y == rt) {
      return {x, y};
    }
    return {x, rt, y};
  }
  void main() {
    rt = 1;
    for (; rt <= n && e[rt].size() != n - 1; ++rt) {
    }
    for (int s, t, ox, oy, r; q--; ) {
      cin >> s >> t >> ox >> oy >> r;
      int c = 0;
      vector<int> X = (ox ? P(s, t) : vector<int>{s}), Y = (oy ? P(s, t) : vector<int>{t});
      for (int i : X) {
        for (int j : Y) {
          c += F(i, j) <= r;
        }
      }
      cout << c << '\n';
    }
  }
};
struct R1 : Solver {
  static const int kL = __lg(kN) + 1;

  int b[kL][kN], d[kN], dc, de[kN];

  void I(int x, int _f) {
    b[0][d[x] = ++dc] = _f, de[x] = de[_f] + 1;
    for (int i : e[x]) {
      if (i != _f) {
        I(i, x);
      }
    }
  }
  int lca(int x, int y) {
    if (x == y) {
      return x;
    }
    if ((x = d[x]) > (y = d[y])) {
      swap(x, y);
    }
    int g = __lg(y - x++);
    return min(b[g][x], b[g][y - (1 << g) + 1], [&](int i, int j) { return d[i] < d[j]; });
  }
  int dis(int x, int y) {
    return de[x] + de[y] - 2 * de[lca(x, y)] + 1;
  }
  void main() {
    I(1, 0);
    for (int i = 0; i < __lg(n); ++i) {
      for (int j = 1; j + (1 << i + 1) - 1 <= n; ++j) {
        b[i + 1][j] = min(b[i][j], b[i][j + (1 << i)], [&](int x, int y) { return d[x] < d[y]; });
      }
    }
    for (int s, t, ox, oy, r; q--; ) {
      cin >> s >> t >> ox >> oy >> r;
      if (ox == 0 && oy == 0) {
        cout << (s == t) << '\n';
      } else if (ox == 1 && oy == 1) {
        cout << dis(s, t) << '\n';
      } else {
        cout << 1 << '\n';
      }
    }
  }
};
struct Brute00 : Solver {
  int f[kN], fa[kN], d[kN];
  vector<int> te[kN], qu;

  void I(int x, int _f) {
    fa[x] = _f;
    te[x].clear();
    for (int i : e[x]) {
      if (i != _f) {
        te[x].push_back(i);
      }
    }
    d[x] = te[x].size();
    for (int i : te[x]) {
      I(i, x);
    }
  }
  void C(int rt) {
    I(rt, 0);
    for (int i = 1; i <= n; ++i) {
      if (!d[i]) {
        qu.push_back(i);
      }
    }
    mt19937 rnd(chrono::steady_clock().now().time_since_epoch().count());
    auto cmp = [&](int x, int y) -> int {
      for (int i = 0; i < min(te[x].size(), te[y].size()); ++i) {
        if (f[te[x][i]] != f[te[y][i]]) {
          return f[te[x][i]] < f[te[y][i]] ? 1 : -1;
        }
      }
      return te[x].size() < te[y].size() ? 1 : te[x].size() == te[y].size() ? 0 : -1;
    };
    int c = 0;
    for (; !qu.empty();) {
      for (int i : qu) {
        sort(te[i].begin(), te[i].end(), [&](int x, int y) { return f[x] > f[y]; });
      }
      shuffle(qu.begin(), qu.end(), rnd);
      sort(qu.begin(), qu.end(), [&](int x, int y) { return cmp(x, y) == 1; });
      for (int i = 0; i < qu.size(); ++i) {
        if (!i || cmp(qu[i], qu[i - 1])) {
          f[qu[i]] = ++c;
        } else {
          f[qu[i]] = c;
        }
      }
      vector<int> nq;
      for (int i : qu) {
        if (!--d[fa[i]]) {
          nq.push_back(fa[i]);
        }
      }
      swap(nq, qu);
    }
  }
  void main() {
    for (int i = 1; i <= n; ++i) {
      te[i].reserve(e[i].size());
    }
    for (int s, t, ox, oy, r; q--; ) {
      cin >> s >> t >> ox >> oy >> r;
      C(s);
      int c = 1;
      for (int i = 1; i <= n; ++i) {
        c += (f[i] > f[t]);
      }
      cout << (c <= r) << '\n';
    }
  }
};
// struct R2 : Solver {
//   int f[kN], fa[kN], d[kN], me[kN];
//   vector<int> te[kN], qu;

//   void I(int x, int _f) {
//     fa[x] = _f;
//     te[x].clear();
//     for (int i : e[x]) {
//       if (i != _f) {
//         te[x].push_back(i);
//       }
//     }
//     d[x] = te[x].size();
//     for (int i : te[x]) {
//       I(i, x);
//     }
//   }
//   void C(int rt) {
//     I(rt, 0);
//     for (int i = 1; i <= n; ++i) {
//       if (!d[i]) {
//         qu.push_back(i);
//       }
//     }
//     mt19937 rnd(chrono::steady_clock().now().time_since_epoch().count());
//     auto cmp = [&](int x, int y) -> int {
//       for (int i = 0; i < min(te[x].size(), te[y].size()); ++i) {
//         if (f[te[x][i]] != f[te[y][i]]) {
//           return f[te[x][i]] < f[te[y][i]] ? 1 : -1;
//         }
//       }
//       return te[x].size() < te[y].size() ? 1 : te[x].size() == te[y].size() ? 0 : -1;
//     };
//     int c = 0;
//     for (; !qu.empty();) {
//       for (int i : qu) {
//         sort(te[i].begin(), te[i].end(), [&](int x, int y) { return f[x] > f[y]; });
//       }
//       shuffle(qu.begin(), qu.end(), rnd);
//       sort(qu.begin(), qu.end(), [&](int x, int y) { return cmp(x, y) == 1; });
//       for (int i = 0; i < qu.size(); ++i) {
//         if (!i || cmp(qu[i], qu[i - 1])) {
//           f[qu[i]] = ++c;
//         } else {
//           f[qu[i]] = c;
//         }
//       }
//       vector<int> nq;
//       for (int i : qu) {
//         if (!--d[fa[i]]) {
//           nq.push_back(fa[i]);
//         }
//       }
//       swap(nq, qu);
//     }
//   }
//   void main() {

//   }
// };

int main() {
  cin.tie(0)->sync_with_stdio(0);
  cin >> tid;
  Solver *sol;
  if (tid == 1) {
    sol = new SubA();
  } else if (tid == 2) {
    sol = new R1();
  } else {
    sol = new Brute00();
  }
  cin >> n;
  for (int i = 1, x, y; i < n; ++i) {
    cin >> x >> y;
    e[x].push_back(y), e[y].push_back(x);
  }
  cin >> q;
  sol->main();
  return 0;
}
/*
0 0
{0} 1
{0,0} 2
{0,0,0} 3
{{0}} w
{{0},0} w+1
{{0},0,0} w+2
{{0},{0}} w2
{{0},{0},0} w2+1
{{0},{0},0,0} w2+2
{{0},{0},{0}} w3
{{0,0}} w^2
{{0,0},{0,0},{0},{0},{0},0} w^2*2+w*3+1
{{0,0,0}} w^3
{{{0}}} w^w
{{{{0}}}} w^w^w

{0} w^0
{0,0} w^0+w^0
{{0}} w^w^0
{x}=w^x
{x,y}={x}+{y}

()
(())
(()())
(()()())
((()))
((())())
((())()())
((())(()))
((()()))

(>)

[咦]
*/