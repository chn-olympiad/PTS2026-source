/*
11:37 began. I don't have any idea.

I only got A. 15pts.

n <= 200, k <= 3000

ulimit -s 2097152
g++ string.cpp -o string -O2 -std=c++14
./string
*/
#include<bits/stdc++.h>
using namespace std;

int __Case, __T, n, k;
string s;

void Solve() {
  cin >> n >> k >> s;
  s = " " + s;
  if(__Case <= 3) {
    int smask = 0;
    for(int i = 1; i <= n; ++i) {
      smask |= ((s[i] - '0') << (i - 1));
    }
    for(int len = n; len <= 15; ++len) {
      for(int i = 0; i < (1 << len); ++i) {
        bool ok = 0;
        for(int j = 0; j + n - 1 < len; ++j) {
          if(((i >> j) & ((1 << n) - 1)) == smask) {
            ok = 1;
            break;
          }
        }
        if(!ok) {
          continue;
        }
        int res = 0;
        for(int l = 0; l < len && res <= k; ++l) {
          for(int r = l, p = 0; r < len && p < n && res <= k; ++r, ++p) {
            if(s[p + 1] - '0' < ((i >> r) & 1)) {
              break;
            }else if(s[p + 1] - '0' > ((i >> r) & 1)) {
              res += len - r;
              break;
            }else {
              if(p == n - 1) {
                break;
              }
              res++;
            }
          }
        }
        if(res == k) {
          for(int j = 0; j < len; ++j) {
            cout << char(((i >> j) & 1) + '0');
          }
          cout << "\n";
          return;
        }
      }
    }
    cout << "Impossible\n";
  }else {
    cout << "Impossible\n";
  }
}

int main() {
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  for(cin >> __Case >> __T; __T--; Solve()) {
  }
  return 0;
}
