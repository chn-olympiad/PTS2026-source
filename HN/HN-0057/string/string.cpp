#include <bits/stdc++.h>

using namespace std;

const int kN = 205;

char rec[kN];
int c, T, n, k;
string s;

bool Calc (int lim) {
  // for (int i = 1; i <= lim; ++i) cout << rec[i];
  // cout << '\n';

  bool flag = 0;
  for (int i = 1; i <= lim - n + 1 && !flag; ++i) {
    bool f = 1;
    for (int j = i; j <= i + n - 1 && f; ++j) {
      f &= rec[j] == s[j - i + 1];
    }
    flag |= f;
  }
  if (!flag) return 0;

  long long res = 0;
  for (int i = 1; i <= lim; ++i) {
    for (int j = i; j <= min (i + n - 1, lim); ++j) {
      if (rec[j] < s[j - i + 1]) {
        res += lim - j + 1;
        break;
      }
      if (rec[j] > s[j - i + 1]) {
        break;
      }
      if (j < i + n - 1) {
        ++res;
      }
    }
  }
  if (res == k) {
    for (int i = 1; i <= lim; ++i) {
      cout << rec[i];
    }
    cout << '\n';
  }
  return res == k;
} 

bool DFS (int d, int lim) {
  if (d == lim + 1) {
    return Calc (lim);
  }
  rec[d] = '0';
  if (DFS (d + 1, lim)) return 1;
  rec[d] = '1';
  if (DFS (d + 1, lim)) return 1;

  return 0;
}

void Solve () {
  // if (c <= 3) {
  //   for (int i = n; i <= 15; ++i) {
  //     if (DFS (1, i)) {
  //       return ;
  //     }
  //   }
  //   cout << "Impossible\n";
  // } else if (c > 3 && c <= 6) {
    int tmp = n * (n + 1) / 2 - 1;
    if (k < tmp) {
      cout << "Impossible\n";
      return ;
    }
    k -= tmp;
    for (int i = 1; i <= n; ++i) cout << s[i];
    if (k % (n - 1) == 0) {
      for (int i = 1; i <= k / (n - 1); ++i) {
        cout << 0;
      }
      cout << '\n';
    } else {
      int res = 0;
      for (int i = 1; i <= n - 2 && k >= res; ++i) {
        res += i;
        if (k >= res && (k - res) % (n - 1) == 0) {
          k -= res;
          for (int j = 1; j <= k / (n - 1); ++j) cout << 0;
          cout << 1;
          for (int j = 1; j <= i; ++j) cout << 0;
          cout << '\n';
          return ;
        }
      }
      for (int len = 2; len <= 2 * n - 4; ++len) {
        for (int i = 1; i <= min (len - 1, n - 2); ++i) {
          int j = len - i;
          if (j > n - 2) continue;
          int res = (i + 1) * i / 2 + (j + 1) * j / 2;
          if (k >= res && (k - res) % (n - 1) == 0) {
            k -= res;
            for (int l = 1; l <= k / (n - 1); ++l) cout << 0;
            cout << 1;
            for (int l = 1; l <= i; ++l) cout << 0;
            cout << 1;
            for (int l = 1; l <= j; ++l) cout << 0;
            cout << '\n';
            return ;
          }
        }
      }      
    }
  // } else if (c > 6 && c <= 9) {
  //   int tmp = n * (n + 1) / 2 - 1;
  //   if (k < tmp) {
  //     cout << "Impossible\n";
  //     return ;
  //   }
  //   k -= tmp;


  // }
}

int main () {
  freopen ("string.in", "r", stdin);
  freopen ("string.out", "w", stdout);
  cin.tie (0); cout.tie (0);

  for (cin >> c >> T; T--;) {
    cin >> n >> k;
    cin >> s; s = " " + s;


    Solve ();
  }
  return 0;
}