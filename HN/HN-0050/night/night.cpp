#include <deque>
#include <algorithm>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

#ifdef LOCAL_IO
#include <iostream>
#else
#include <fstream>
const string FILENAME = "night";
ifstream cin(FILENAME + ".in");
ofstream cout(FILENAME + ".out");
#endif

constexpr int kN = 251;

int tid, tt, n, m, a[kN], b[kN];

struct Solver {
  virtual void main() = 0;
};
struct Brute : Solver {
  void main() {
    for (int i = 0; i < (1 << n - m); ++i) {
      deque<int> q(a + 1, a + n + 1);
      for (int j = 0; j < n - m; ++j) {
        if (i >> j & 1) {
          int x = q.back();
          q.pop_back();
          int y = q.back();
          q.pop_back();
          q.push_front(x ^ y);
        } else {
          int x = q.front();
          q.pop_front();
          int y = q.front();
          q.pop_front();
          q.push_back(x ^ y);
        }
      }
      bool f = 1;
      for (int j = 1; j <= m; ++j) {
        f &= q[j - 1] == b[j];
      }
      if (f) {
        cout << "Yes\n";
        for (int j = 0; j < n - m; ++j) {
          cout << 1 + (i >> j & 1) << ' ';
        }
        cout << '\n';
        return;
      }
    }
    cout << "No\n";
  }
};
struct M1 : Solver {
  void main() {
    int s = 0;
    for (int i = 1; i <= n; ++i) {
      s ^= a[i];
    }
    if (b[1] == s) {
      cout << "Yes\n";
      for (int i = 1; i < n; ++i) {
        cout << "1 ";
      }
      cout << '\n';
    } else {
      cout << "No\n";
    }
  }
};
struct M2 : Solver {
  bool f[2][kN][kN][kN];
  bool pf[2][kN][kN][kN];

  M2() {
    fill_n(f[0][0][0], 2 * kN * kN * kN, 0);
    f[0][1][1][0] = f[1][0][1][1] = 1;
    for (int i = 3; i < kN; ++i) {
      for (int x = 0; x <= i; ++x) {
        for (int y = 1; y <= i - x; ++y) {
          int z = i - x - y;
          if (!x && !z) {
            continue;
          }
          for (int o = 0; o < 2; ++o) {
            if (x == 0 && y >= 2 && f[!o][y - 2][z][1]) {
              f[o][x][y][z] = 1, pf[o][x][y][z] = 0;
            } else if (x >= 2 && f[o][x - 2][y][z + 1]) {
              f[o][x][y][z] = 1, pf[o][x][y][z] = 0;
            } else if (z == 0 && y >= 2 && f[!o][1][x][y - 2]) {
              f[o][x][y][z] = 1, pf[o][x][y][z] = 1;
            } else if (z >= 2 && f[o][x + 1][y][z - 2]) {
              f[o][x][y][z] = 1, pf[o][x][y][z] = 1;
            }
          }
        }
      }
    }
  }
  void M(int o, int x, int y, int z) {
    for (; x + y + z > 2; ) {
      if (!pf[o][x][y][z]) {
        cout << 1 << ' ';
        if (x == 0) {
          o ^= 1, x = y - 2, y = z, z = 1;
        } else {
          x -= 2, ++z;
        }
      } else {
        cout << 2 << ' ';
        if (z == 0) {
          o ^= 1, z = y - 2, y = x, x = 1;
        } else {
          z -= 2, ++x;
        }
      }
    }
  }
  void main() {
    int s = 0;
    for (int i = 1; i <= n; ++i) {
      s ^= a[i];
    }
    if (s != (b[1] ^ b[2])) {
      cout << "No\n";
      return;
    }
    for (int x = 0; x < n; ++x) {
      for (int y = 0; y < n; ++y) {
        if (x + y >= n) {
          continue;
        }
        int s0 = 0;
        for (int i = 1; i <= x; ++i) {
          s0 ^= a[i];
        }
        for (int i = n - y + 1; i <= n; ++i) {
          s0 ^= a[i];
        }
        if (s0 == b[1]) {
          int c = n - x - y;
          // cout << 0 << ' ' << x << ' ' << c << ' ' << y << '\n';
          if (f[0][x][c][y]) {
            cout << "Yes\n";
            M(0, x, c, y);
            cout << '\n';
            return;
          }
        } else if (s0 == b[2]) {
          int c = n - x - y;
          // cout << 1 << ' ' << x << ' ' << c << ' ' << y << '\n';
          if (f[1][x][c][y]) {
            cout << "Yes\n";
            M(1, x, c, y);
            cout << '\n';
            return;
          }
        }
      }
    }
    cout << "No\n";
  }
};
struct SubB : Solver {
  bool f[kN][kN][2];
  int p[kN][kN];

  void main() {
    copy_n(a + 3, n - 2, a + 1), a[n - 1] = 1, --n;
    copy_n(b + 3, m - 2, b + 1), b[m - 1] = 1, --m;
    // for (int i = 1; i <= n; ++i) {
    //   cout << a[i] << ' ';
    // }
    // cout << '\n';
    // for (int i = 1; i <= m; ++i) {
    //   cout << b[i] << ' ';
    // }
    // cout << '\n';
    fill(f[0][0], f[n][m + 1], 0);
    f[0][0][1] = 1;
    for (int i = 1; i <= n; ++i) {
      for (int j = 1; j <= m; ++j) {
        int s = 0;
        for (int k = i; k >= 1; --k) {
          s ^= a[k];
          if (s == b[j]) {
            bool g = 0, g1 = 0;
            if (i == n) {
              int x = i - k;
              if (x % 3 == 0) {
                int v = 1 + x / 2;
                if (x & 1) {
                  g = v >= 2;
                } else {
                  g = 1;
                }
              }
            } else {
              int x = i - k + 1;
              if (x == 1) {
                g1 = 1;
              }
              if (x % 3 == 1) {
                int v = x / 2;
                if (x & 1) {
                  g = v >= 2;
                } else {
                  g = 1;
                }
              }
            }
            // if (g) {
            //   cout << i << ' ' << j << ' ' << k << ' ' << g << endl;
            // }
            if (g && (f[k - 1][j - 1][0] || f[k - 1][j - 1][1])) {
              f[i][j][0] = 1, p[i][j] = k;
            }
            if (g1 && f[k - 1][j - 1][1]) {
              f[i][j][1] = 1, p[i][j] = k;
            }
          }
        }
      }
    }
    if (f[n][m][0] || f[n][m][1]) {
      cout << "Yes\n";
      vector<int> ans(n - m);
      int h = 0, t = n - m - 1;
      int i = n;
      for (int _ = m; _ >= 1; --_) {
        int k = p[i][_];
        if (i == n) {
          int x = i - k;
          for (int v = 0; v < x / 2; ++v) {
            ans[h++] = 2;
          }
          if (x & 1) {
            ans[h++] = 1, ans[h++] = 2;
          }
          int vx = 0, vy = 1 + x / 2 - (x & 1);
          int _t = t - (vy - 1) + 1;
          for (int u = _t; u <= t; ++u) {
            if (vx >= 2) {
              ans[u] = 2;
              vx -= 2, ++vy;
            } else {
              ans[u] = 1;
              ++vx, vy -= 2;
            }
          }
          t = _t - 1;
        } else {
          int x = i - k + 1;
          if (x == 1) {
            break;
          }
          for (int v = 0; v < x / 2; ++v) {
            ans[h++] = 2;
          }
          if (x & 1) {
            ans[h++] = 1, ans[h++] = 2;
          }
          int vx = 0, vy = x / 2 - (x & 1);
          int _t = t - (vy - 1) + 1;
          for (int u = _t; u <= t; ++u) {
            if (vx >= 2) {
              ans[u] = 2;
              vx -= 2, ++vy;
            } else {
              ans[u] = 1;
              ++vx, vy -= 2;
            }
          }
          t = _t - 1;
        }
        i = k - 1;
      }
      for (int j : ans) {
        cout << j << ' ';
      }
      cout << '\n';
    } else {
      cout << "No\n";
    }
  }
};

int main() {
  cin.tie(0)->sync_with_stdio(0);
  cin >> tid;
  Solver *sol;
  if (tid == 3) {
    sol = new M1();
  } else if (4 <= tid && tid <= 6) {
    sol = new M2();
  } else if (7 <= tid && tid <= 11) {
    sol = new SubB();
  } else {
    sol = new Brute();
  }
  for (cin >> tt; tt--; ) {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
      cin >> a[i];
    }
    for (int i = 1; i <= m; ++i) {
      cin >> b[i];
    }
    sol->main();
  }
  return 0;
}