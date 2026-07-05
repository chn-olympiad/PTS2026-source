#include <cassert>
#include <bitset>
#include <algorithm>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

#ifdef LOCAL_IO
#include <iostream>
#else
#include <fstream>
const string FILENAME = "string";
ifstream cin(FILENAME + ".in");
ofstream cout(FILENAME + ".out");
#endif

constexpr int kN = 201, kK = 3001;

int tid, tt, n, k;
string s;

struct Solver {
  virtual void main() = 0;
};
struct SubA : Solver {
  void main() {
    int sv = 0;
    for (int i = 1; i <= n; ++i) {
      sv |= (s[i] - '0') << i - 1;
    }
    for (int l = n; l <= 15; ++l) {
      for (int i = 0; i < (1 << l); ++i) {
        bool f = 0;
        for (int j = 0; j <= l - n; ++j) {
          f |= ((i >> j) & ((1 << n) - 1)) == sv;
        }
        if (f) {
          int ks = 0;
          for (int p = 0; p < l; ++p) {
            for (int q = p; q < l; ++q) {
              int fl = -1;
              for (int j = 0; j <= min(n - 1, q - p); ++j) {
                if ((i >> p + j & 1) != (sv >> j & 1)) {
                  fl = (i >> p + j & 1) < (sv >> j & 1);
                  break;
                }
              }
              if (fl == -1) {
                fl = q - p + 1 < n;
              }
              ks += fl;
            }
          }
          if (ks == k) {
            for (int j = 0; j < l; ++j) {
              cout << (i >> j & 1);
            }
            cout << '\n';
            return;
          }
        }
      }
    }
    cout << "Impossible\n";
  }
};
struct SubB : Solver {
  int c[kK], f[kK], p[kK];

  void main() {
    if (n == 1) {
      if (k == 0) {
        cout << "0\n";
      } else {
        cout << "Impossible\n";
      }
      return;
    }
    fill_n(f, k + 1, 1e9), fill_n(p, k + 1, -1);
    f[0] = 0, p[0] = 0;
    for (int i = 1; i <= k; ++i) {
      c[i] = (i + (i - min(i, n - 1) + 1)) * min(i, n - 1) / 2;
      for (int j = 0; j <= k - c[i]; ++j) {
        if (f[j] + i + 1 < f[j + c[i]]) {
          f[j + c[i]] = f[j] + i + 1, p[j + c[i]] = i;
        }
      }
    }
    int ans = 1e9, sp = -1;
    for (int i = n; i <= k; ++i) {
      if (k >= c[i] && f[k - c[i]] + i < ans) {
        ans = f[k - c[i]] + i, sp = i;
      }
    }
    if (sp == -1) {
      cout << "Impossible\n";
      return;
    }
    for (; k; k -= c[sp], sp = p[k]) {
      // cout << sp << ' ';
      cout << string(sp, '0');
      if (k != c[sp]) {
        cout << '1';
      }
    }
    cout << '\n';
  }
};
struct SubC : Solver {
  static constexpr int kS = 401, kN = 51;
  bitset<kK> f[kS][kN];

  void main() {
    // if (k < (n + 1) * n / 2 - 1) {
    //   cout << "Impossible\n";
    //   return;
    // }
    bitset<kK> tf;
    for (int l = n; l < kS; ++l) {
      // int _k = (l + 1) * l / 2 - k;
      // if (_k <= 0) {
      //   continue;
      // }
      for (int i = 0; i <= l; ++i) {
        for (int j = 0; j <= n; ++j) {
          f[i][j].reset();
        }
      }
      f[0][0].set(0);
      for (int i = 1; i <= l; ++i) {
        for (int j = 0; j <= n; ++j) {
          f[i][0] |= f[i - 1][j];
          f[i][min(n, j + 1)] |= f[i - 1][j];
        }
        f[i][n] <<= l - i + 1;
      }
      for (int j = 0; j <= n; ++j) {
        for (int u = 0; u < min(kK, (l + 1) * l / 2 + 1); ++u) {
          if (f[l][j].test(u) && (l + 1) * l / 2 - u < kK) {
            // cout << (l + 1) * l / 2 << ' ' << u << endl;
            tf.set((l + 1) * l / 2 - u);
          }
        }
        // if (f[l][j].test(_k)) {
        //   string ans;
        //   for (int _ = l - 1; _ >= 0; --_) {
        //     if (j == 0) {
        //       ans += '0';
        //       for (int k = 0; k <= n; ++k) {
        //         if (f[_][k].test(_k)) {
        //           j = k;
        //           break;
        //         }
        //       }
        //     } else {
        //       ans += '1';
        //       if (j == n) {
        //         _k -= l - _;
        //         if (f[_][n].test(_k)) {
        //           j = n;
        //         } else {
        //           j = n - 1;
        //         }
        //       } else {
        //         --j;
        //       }
        //     }
        //   }
        //   reverse(ans.begin(), ans.end());
        //   cout << ans << '\n';
        //   return;
        // }
      }
    }
    cout << n << endl;
    for (int i = (n + 1) * n / 2 - 1; i < kK; ++i) {
      cout << i << ' ' << tf.test(i) << endl;
      assert(tf.test(i));
    }
    // cout << endl;
    // cout << "Impossible\n";
  }
};

int main() {
  cin.tie(0)->sync_with_stdio(0);
  Solver *sol = new SubC();
  for (n = 1; n <= 50; ++n) {
    sol->main();
  }
  // cin >> tid;
  // Solver *sol;
  // if (4 <= tid && tid <= 6) {
  //   sol = new SubB();
  // } else if (7 <= tid && tid <= 9) {
  //   sol = new SubC();
  // } else {
  //   sol = new SubA();
  // }
  // for (cin >> tt; tt--; ) {
  //   cin >> n >> k >> s, s = "#" + s;
  //   sol->main();
  // }
  return 0;
}