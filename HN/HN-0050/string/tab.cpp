#include <algorithm>
#include <vector>
#include <set>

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
    set<int> tvk;
    for (int l = n; l <= 15; ++l) {
      set<int> vk;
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
          vk.insert(ks);
          // if (ks == k) {
          //   for (int j = 0; j < l; ++j) {
          //     cout << (i >> j & 1);
          //   }
          //   cout << '\n';
          //   return;
          // }
        }
      }
      int x = *vk.begin(), y = *vk.rbegin();
      for (int i : vk) {
        tvk.insert(i);
      }
      cout << l << ' ' << x << ',' << y << ": ";
      for (int i = x; i <= y; ++i) {
        if (!tvk.count(i)) {
          cout << i << ' ';
        }
      }
      // for (int i : vk) {
      //   cout << i << ' ';
      // }
      cout << '\n';
    }
    // cout << "Impossible\n";
    cout << '\n';
  }
};

int main() {
  cin.tie(0)->sync_with_stdio(0);
  cin >> tid;
  Solver *sol;
  sol = new SubA();
  for (cin >> tt; tt--; ) {
    cin >> n >> k >> s, s = "#" + s;
    sol->main();
  }
  return 0;
}