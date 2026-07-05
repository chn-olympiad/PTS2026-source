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
      int n, m; cin >> n >> m;
      int x;
      for(int i = 1; i <= n + m; i++) {
        cin >> x;
      }
      int k = n - m;
      Cout "Yes" Endl;
      while(k--) Cout "1 ";
      Cout Endl;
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
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ZJ041 :: main();
  return 0;
}
#endif
/*
g++ night.cpp -o o -std=gnu++14 -O2 -static -DLOCAL -Wall
*/