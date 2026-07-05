#include <bits/stdc++.h>
#define N 100010
using namespace std;

int c, n, m, u, v, s, t, ox, oy, r, rt, ans;
vector<int> g[N];
signed main() {
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);
	scanf ("%d%d", &c, &n);
	for (int i = 1; i < n; i++) {
		scanf ("%d%d", &u, &v);
		g[u].push_back (v);
		g[v].push_back (u);
	}
	for (int i = 1; i <= n; i++) // T1
		if (g[i].size() == n - 1)
			rt = i;
	scanf ("%d", &m);
	while (m--) {
		scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		ans = 0;
		if (rt) { // T1
			// x = rt: axy = 0, axrt = {0,0...0}
			// x != rt: axy = 0, axrt = {0,0...0}, axx = {{0,0...0},0}
			vector<int> X, Y;
			if (!ox || s == t)
				X.push_back (s);
			else {
				if (s != rt)
					X.push_back (s);
				X.push_back (rt);
				if (t != rt)
					X.push_back (t);
			}
			if (!oy || s == t)
				Y.push_back (t);
			else {
				if (t != rt)
					Y.push_back (t);
				Y.push_back (rt);
				if (s != rt)
					Y.push_back (s);
			}
			for (int x : X)
				for (int y : Y) {
					int rk;
					if (n == 2 || x == rt)
						rk = x == y ? 1 : 2;
					else {
						if (y == x)
							rk = 1;
						else if (y == rt)
							rk = 2;
						else
							rk = 3;
					}
					ans += rk <= r;
				}
			printf ("%d\n", ans);
			continue;
		}
	}
	return 0;
}


