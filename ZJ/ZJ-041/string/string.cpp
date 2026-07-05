#include<bits/stdc++.h>
using namespace std;
namespace ZJ041 {
  #define getchar getchar_unlocked
  template<typename T>
  void _read(T&x) {
    char ch = getchar(); bool t = 0;
    while(ch < '0' || '9' < ch) {
      if(ch == '-') t = 1;
      ch = getchar();
    }
    x = 0;
    while('0' <= ch && ch <= '9') {
      x = x * 10 + (ch ^ 48);
      ch = getchar();
    }
    if(t) x = -x;
  }
  void read() {}
  template<typename T, typename...T2>
  void read(T&x, T2&...oth) {
    _read(x), read(oth...);
  }
  #undef getchar
  #define Cout cout <<
  #define Endl << '\n'
  #define W << ' ' <<
  int main() {
    int cc, T; cin >> cc >> T;
    while(T--) {
      int n, k; cin >> n >> k;
      string s; cin >> s;
      if(all_of(s.begin(), s.end(), [&](auto x)->bool{return x == '0';})) {
        Cout "Impossible" Endl;
      } else {
        auto chk = [&](string&s, string&t) -> bool {
          int n = s.size(), m = t.size();
          bool suc = 0;
          for(int i = 0; i + n - 1 < m; i++) {
            bool fai = 0;
            for(int j = 0; j < n; j++) {
              if(s[j] != t[i + j]) {
                fai = 1; break;
              }
            }
            if(fai == 0) {
              suc = 1; break;
            }
          }
          if(suc == 0) return 0;
          int c = 0;
          for(int i = 0; i < m; i++) {
            for(int j = 1; i + j - 1 < m; j++) {
              if(t.substr(i, j) < s) ++c;
              if(c > k) return 0;
            }
          }
          return c == k;
        };
        for(int m = n; m <= 20; m++) {
          string t;
          for(int i = 0; i < m; i++) t.push_back(' ');
          for(int i = 0; i < (1 << m); i++) {
            for(int j = 0; j < m; j++)
              t[j] = '0' + ((i >> j) & 1);
            if(chk(s, t)) {
              Cout t.size() Endl;
              Cout t Endl; goto suc;
            }
          }
        }
        Cout "Impossible" Endl;
        suc:;
      }
    }
    return 0;
  }
}
#ifdef LOCAL
signed main(int argc, char*argv[]) {
  if(argc >= 3) {
    freopen(argv[1], "r", stdin);
    freopen(argv[2], "w", stdout);
  }
  ZJ041 :: main();
  return 0;
}
#else
signed main() {
  cin.tie(0) -> sync_with_stdio(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ZJ041 :: main();
  return 0;
}
#endif
/*
g++ string.cpp -o o -std=gnu++14 -O2 -static -DLOCAL -Wall
*/