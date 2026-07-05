#include <bits/stdc++.h>
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
const int N = 55, K = 505, S = 33;
int read() {
  char ch = getchar(); int x = 0, f = 1;
  while(ch < '0' || ch > '9') {if(ch == '-') f = -1; ch = getchar();}
  while(ch >= '0' && ch <= '9') x = x * 10 + ch - '0', ch = getchar();
  return x * f;
}
int f[3005];
signed LJY() {
  memset(f, 0x3f, sizeof(f)); f[0] = 0; int n = 2000;
  For(i, 0, n - 1) For(j, 1, 50) if(i + j * (j + 1) / 2 <= n)
    f[i + j * (j + 1) / 2] = min(f[i + j * (j + 1) / 2], f[i] + j + 1);
  int Mx = 0; For(i, 0, n) Mx = max(Mx, f[i]); printf("%d\n", Mx);
}