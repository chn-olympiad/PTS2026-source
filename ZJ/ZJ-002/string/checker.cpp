#include <bits/stdc++.h>
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
int read() {
  char ch = getchar(); int x = 0, f = 1;
  while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
  while(ch >= '0' && ch <= '9') x = x * 10 + ch - '0', ch = getchar();
  return x * f;
}
signed LJY() {
  string s, t;
  cin >> s >> t;
  int n = s.size(), m = t.size(), res = 0;
  For(i, 0, m - 1) {
    string tmp = "";
    For(j, i, m - 1) tmp += t[j], res += tmp < s;
  } cout << res << endl;
}