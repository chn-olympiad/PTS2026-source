#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 7;

int read() {
  int x = 0; char c = getchar();
  while (c < '0' || c > '9') c = getchar();
  while ('0' <= c && c <= '9')
  	x = x * 10 + c - '0', c = getchar();
  return x;
}

int n, m;
vector<int> e[N];

void sol1() {
  int rt = 0;
  for (int i = 1; i <= n; i ++)
  	if (e[i].size() == n - 1) rt = i;
  auto f = [&](int x, int y) {
  	if (x == rt) return (y == rt ? 1 : 2);
  	return (y == rt ? 2 : (y == x ? 1 : 3));
  };
  for (int i = 1, s, t, ox, oy, r; i <= m; i ++) {
  	s = read(), t = read(), ox = read(), oy = read(), r = read();
  	vector<int> X, Y;
  	X.push_back(s), Y.push_back(t);
  	if (s != t) {
  	  if (ox) {
  	  	X.push_back(t);
  	  	if (s != rt && t != rt)
  	  	  X.push_back(rt);
	  }
	  if (oy) {
	  	Y.push_back(s);
	  	if (s != rt && t != rt)
	  	  Y.push_back(rt);
	  }
	}
	int ans = 0;
	for (int u : X) for (int v : Y)
	  if (f(u, v) <= r) ans ++;
	cout << ans << '\n';
  }
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  int c = read();
  n = read();
  for (int i = 1, u, v; i < n; i ++) {
  	u = read(), v = read();
  	e[u].push_back(v), e[v].push_back(u);
  }
  m = read();
  if (c == 1) sol1();
  return 0;
}

