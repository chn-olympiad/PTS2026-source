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
int c, n, m, a[255], b[255];
map<vector<int>, int> id; int tot; pair<int, int> pre[1 << 21]; vector<int> val[1 << 21];
void ljy() {
  n = read(), m = read();
  For(i, 1, n) a[i] = read(); For(i, 1, m) b[i] = read();
  if(c <= 2) {
    vector<int> S(a + 1, a + 1 + n), T(b + 1, b + 1 + m); queue<int> Q;
    id.clear(); tot = 0; id[S] = ++tot; val[tot] = S; Q.emplace(tot);
    while(!Q.empty()) {
      int u = Q.front(); Q.pop(); vector<int> now = val[u];
      if(now == T) {
        puts("Yes"); int x = u; vector<int> rd;
        while(x != 1) rd.emplace_back(pre[x].first), x = pre[x].second;
        reverse(rd.begin(), rd.end());
        for(int x within rd) printf("%d ", x); puts(""); return;
      }
      int len = now.size(); if(now.size() <= 1) continue;
      vector<int> to; to.emplace_back(now[len - 2] ^ now[len - 1]);
      For(i, 0, len - 3) to.emplace_back(now[i]);
      if(!id.count(to)) id[to] = ++tot, val[tot] = to, pre[tot] = {2, u}, Q.emplace(tot);
      to.clear(); For(i, 2, len - 1) to.emplace_back(now[i]); to.emplace_back(now[0] ^ now[1]);
      if(!id.count(to)) id[to] = ++tot, val[tot] = to, pre[tot] = {1, u}, Q.emplace(tot);
    } puts("No"); return;
  } else if(c == 3) {
    int sum = 0; For(i, 1, n) sum ^= a[i];
    if(sum != b[1]) puts("No");
    else {puts("Yes"); For(i, 1, n - 1) printf("2 "); puts("");} return;
  } else {
    int sum = 0; For(i, 1, n) sum ^= a[i]; For(i, 1, m) sum ^= b[i];
    if(!sum) {puts("Yes"); For(i, 1, n - m) printf("2 "); puts("");}
    else puts("No");
  }
}
signed LJY() {
  freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
  c = read(); int T = read(); while(T--) ljy();}