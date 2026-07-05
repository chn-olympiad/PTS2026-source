#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5 + 5;
vector<int> g[N];
int cas, n, u, v, m, s, t, ox, oy, r, root, x[N], y[N], tx, ty;
int f(int x, int y) {
	if (x == y) return 1;
	if (x == root) return 2;
	else {
		if (y == root) {
			return 2;
		} else {
			return 3;
		}
	}
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> cas >> n;
	for (int i = 1; i < n; i++) {
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		if ((int)g[i].size() == n - 1) {
			root = i; break;
		}
	}
	cin >> m;
	while (m--) {
		cin >> s >> t >> ox >> oy >> r;
		tx = ty = 0;
		if (!ox) {
			x[++tx] = s;
		} else {
			x[++tx] = s;
			if (t != s) x[++tx] = t;
			if (s != root and t != root) x[++tx] = root;
		}
		if (!oy) {
			y[++ty] = t;
		} else {
			y[++ty] = s;
			if (t != s) y[++ty] = t;
			if (s != root and t != root) y[++ty] = root;
		}
		int ans = 0;
		for (int i = 1; i <= tx; i++) {
			for (int j = 1; j <= ty; j++) {
				if (f(x[i], y[j]) <= r) {
					ans++;
				}
			}
		}
		cout << ans << '\n';
	}
}
