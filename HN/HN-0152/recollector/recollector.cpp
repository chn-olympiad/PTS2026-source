#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 5005, ko = 998244353;

int c, t, n, inv[kMaxN], ans;
unordered_map<int, int> g, _g;

int Q(int x, int y) {
  int a = 1;
  for (; y; y >>= 1, x = 1LL * x * x % ko) {
    (y & 1) && (a = 1LL * x * a % ko);
  }
  return a;
}

struct V {
  int x[kMaxN], v, a;
  vector<int> e, g;
} v[kMaxN];

void S(int x, int f) {
  if (v[x].e.size() - !!f == 0) {
    v[x].x[1] = 1;
  }
  for (int i : v[x].e) {
    if (i != f) {
      S(i, x);
    }
  }
  for (int i : v[x].e) {
    if (i != f) {
      g.clear();
      g[0] = 1;
      for (int j : v[x].e) {
        if (j != f && j != i) {
          for (auto k : g) {
            for (int t : v[j].g) {
              _g[k.first + t] = (_g[k.first + t] + 1LL * k.second * v[j].x[t]) % ko;
            }
          }
          g.clear();
          for (auto k : _g) {
            g[k.first] = k.second;
          }
          _g.clear();
        }
      }
      for (int j : v[i].g) {
        for (auto k : g) {
          int o = 1LL * k.second * v[i].x[j] % ko * j % ko * inv[j + k.first] % ko;
          v[x].x[j + 1] = (v[x].x[j + 1] + o) % ko;
          v[i].v = (v[i].v + o) % ko;
        }
      }
    }
  }
  for (int i = 1; i <= n; i++) {
    if (v[x].x[i]) {
      v[x].g.push_back(i);
    }
  }
}

void G(int x, int f) {
  v[x].a = (v[f].a + 1 + ko - v[x].v) % ko;
  ans = (ans + v[x].a) % ko;
  for (int i : v[x].e) {
    if (i != f) {
      G(i, x);
    }
  }
}

int main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  cin.tie(0) -> sync_with_stdio(0);
  for (int i = 1; i < kMaxN; i++) {
    inv[i] = Q(i, ko - 2);
  }
  for (cin >> c >> t; t--;) {
    cin >> n;
    fill(v + 1, v + n + 1, v[0]);
    for (int i = 1, x, y; i < n; i++) {
      cin >> x >> y;
      v[x].e.push_back(y), v[y].e.push_back(x);
    }
    S(1, 0);
    ans = 0, v[1].v = 1;
    G(1, 0);
    cout << ans << "\n";
  }
  return 0;
}