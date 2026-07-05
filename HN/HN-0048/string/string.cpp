#include <iostream> 

using namespace std;

void file () {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
}

int cid;

namespace solveA {
  const int N = 15, kN = N + 3; 
  int n, k; 
  int a[kN], b[kN];
  
  void main () {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
      char c;
      cin >> c;
      a[i] = c - '0';
    }
    for (int len = n; len <= N; ++len) {
      for (int s = 0; s < (1 << len); ++s) {
        for (int i = 0; i < len; ++i) {
          b[i + 1] = (s >> i) & 1;
        }
        bool match = 0; 
        for (int l = 1; l <= len - n + 1; ++l) {
          bool fl = 1;
          for (int i = 0; i < n; ++i) {
            fl &= b[l + i] == a[i + 1];
          }
          if (fl) {
            match = 1;
            break;
          }
        }
        if (!match) continue;
        int cnt = 0; 
        for (int l = 1; l <= len; ++l) {
          bool less = 0;
          for (int r = l; r <= len; ++r) {
            if (less) {
              ++cnt;
              continue;
            }
            if (r - l + 1 > n) break;
            if (b[r] < a[r - l + 1]) {
              less = 1;
              ++cnt;
              continue;
            }
            if (b[r] > a[r - l + 1]) {
              break;
            }
            if (r - l + 1 != n) ++cnt;
          }
        }
        if (cnt == k) {
          for (int i = 1; i <= len; ++i) {
            cout << b[i];
          }
          cout << '\n';
          return; 
        }
      }
    }
    cout << "Impossible" << '\n';
  }
}

namespace solveB {
  const int kN = 3e3 + 5;
  const int inf = 1e9;
  int n, k;
  int f[kN], g[kN], tp[kN];

  void print (int x) {
    if (!tp[x]) {
      for (int i = 1; i <= g[x]; ++i) {
        cout << 0;
      }
      return;
    }
    for (int i = 1; i <= tp[x]; ++i) {
      cout << 0;
    }
    cout << 1;
    print(x - f[tp[x]]);
  }

  void main () {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
      char c;
      cin >> c;
    }
    if (n == 1) return cout << "Impossible" << '\n', void();
    for (int i = 1; i <= k; ++i) {
      if (i < n) {
        f[i] = f[i - 1] + i;
      }
      else {
        f[i] = f[i - 1] + n - 1;
      }
    }
    if (f[n] > k) return cout << "Impossible" << '\n', void();
    for (int i = 0; i <= k; ++i) {
      g[i] = inf;
      tp[i] = -1;
    }
    for (int i = 1; i <= k; ++i) {
      if (f[i] <= k) {
        g[f[i]] = i;
        tp[i] = 0;  
      }
    }
    g[0] = 0; 
    for (int i = 1; i <= k; ++i) {
      for (int j = 1; f[j] < i; ++j) {
        if (j + 1 + g[i - f[j]] <= g[i]) {
          tp[i] = j;
          g[i] = j + 1 + g[i - f[j]];
        }
      }
    }
    int ans = inf, dt = 0; 
    for (int t = n; f[t] <= k; ++t) {
      if (f[t] == k) {
        for (int i = 1; i <= t; ++i) {
          cout << 0;
        }
        cout << '\n';
        return; 
      }
      int val = t + 1 + g[k - f[t]];
      if (val <= ans) {
        ans = val;
        dt = t;
      }
    }
    for (int i = 1; i <= dt; ++i) {
      cout << 0;
    }
    cout << 1;
    print(k - f[dt]);
    cout << '\n';
  }
}

namespace solveC {
  const int kN = 3e3 + 5; 
  const int kM = 105;
  int n, k;
  int len;
  int f[kN], ans[kN];
  int dp[kM][kM][kM];

  void print (int i, int j, int p) {
    if (!i) return;
    if (!p) {
      for (int p = 0; p <= n; ++p) {
        if (dp[i - 1][j][p]) {
          cout << 0;
          print(i - 1, j, p);
          return;
        }
      }
    }
    cout << 1;
    int _j = j - (p >= n ? i - (n - 1) : 0);
    if (dp[i - 1][_j][p] && p == n) {
      print(i - 1, _j, p);
    }
    else {
      print(i - 1, _j, p - 1);
    } 
  }

  void main () {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
      char c;
      cin >> c;
    }
    for (len = 1; len * (len + 1) / 2 < k; ++len) {
    }
    for (int i = 1; i <= k; ++i) {
      if (i < n) f[i] = 0; 
      else f[i] = f[i - 1] + i - n + 1;
    }
    k = len * (len + 1) / 2 - k;
    if (f[len] < k) {
      return cout << "Impossible" << '\n', void();
    }
    for (int i = 0; i <= len; ++i) {
      for (int j = 0; j <= k; ++j) {
        for (int p = 0; p <= n; ++p) {
          dp[i][j][p] = 0; 
        }
      }
    }
    dp[0][0][0] = 1;
    for (int i = 1; i <= len; ++i) {
      for (int j = 0; j <= k; ++j) {
        for (int p = 0; p <= n; ++p) { 
          dp[i][j][0] |= dp[i - 1][j][p];
          int _j = j + (p + 1 >= n ? i - (n - 1) : 0);
          if (_j <= k)
          dp[i][_j][min(p + 1, n)] |= dp[i - 1][j][p];
        }
      }
    }
    for (int p = 0; p <= n; ++p) {
      if (dp[len][k][p]) {
        print(len, k, p);
        cout << '\n';
        return; 
      }
    }
    return cout << "Impossible" << '\n', void();
  }
}

void fakemain () {
  if (cid <= 3) return solveA::main();
  if (cid <= 6) return solveB::main();
  if (cid <= 9) return solveC::main();
}

int main () {
  file();
  cin.tie(0)->sync_with_stdio(0);
  int t;
  cin >> cid >> t;
  while (t--) fakemain();
  return 0; 
}