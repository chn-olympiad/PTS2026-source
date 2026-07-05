#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 7, P = 20;
int c, n, m, in[N], fa[N][P], dep[N];
vector<int> g[N];

void dfs(int u, int pa) {
	fa[u][0] = pa, dep[u] = dep[pa] + 1;
	for (auto v : g[u]) {
		if (v == pa) continue;
		dfs(v, u);
	}
}
int lca(int x, int y) {
	if (dep[x] < dep[y]) swap(x, y);
	for (int d = dep[x] - dep[y], i = P - 1; ~i; --i)
		if ((d >> i) & 1) x = fa[x][i];
	if (x == y) return x;
	for (int i = P - 1; ~i; --i)
		if (fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
	return fa[x][0];
}
void Solve_1() {
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v;
		in[u]++, in[v]++;
	}
	int rt = 0;
	for (int i = 1; i <= n; ++i)
		if (in[i] > 1) {
			rt = i;
			break;
		}
	cin >> m;
	for (int i = 1; i <= m; ++i) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (ox == 0 && oy == 0) {
			if (s == rt) {
				if (t == rt) {
					cout << (r >= 1) << endl;
				} else {
					cout << (r >= 2) << endl;
				}
			} else {
				if (t == s) {
					cout << (r >= 1) << endl;
				} else if (t == rt) {
					cout << (r >= 2) << endl;
				} else {
					cout << (r >= 3) << endl;
				}
			}
		}
		if (ox + oy == 1) {
			if (s == rt) {
				if (t == rt) {
					cout << (r >= 1) << endl;
				} else {
					if (r == 1) cout << 1 << endl;
					else cout << 2 << endl;
				}
			} else {
				if (t == s) {
					cout << (r >= 1) << endl;
				} else if (t == rt) {
					if (r == 1) cout << 1 << endl;
					else cout << 2 << endl;
				} else {
					if (r <= 2) cout << r << endl;
					else cout << 3 << endl;
				}
			}
		}
		if (ox == 1 && oy == 1) {
			if (s == rt) {
				if (t == rt) {
					cout << (r >= 1) << endl;
				} else {
					if (r == 1) cout << 2 << endl;
					else cout << 4 << endl;
				}
			} else {
				if (t == s) {
					cout << (r >= 1) << endl;
				} else if (t == rt) {
					if (r == 1) cout << 2 << endl;
					else cout << 4 << endl;
				} else {
					if (r == 1) cout << 3 << endl;
					else if (r == 2) cout << 7 << endl;
					else cout << 9 << endl;
				}
			}
		}
	}
}

void Solve_2() {
	cin >> m;
	while (m--) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (s == t) {
			cout << 1 << endl;
			continue;
		}
		if (ox == 0 && oy == 0) {
			cout << 0 << endl;
		} else if (ox + oy == 1) {
			cout << 1 << endl;
		} else {
			cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << endl;
		}
	}
}
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> n;
	if (c == 1) {
		Solve_1();
		return 0;
	}
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1, 0);
	for (int j = 1; j < P; ++j)
		for (int i = 1; i <= n; ++i)
			fa[i][j] = fa[fa[i][j - 1]][j - 1];
	if (c == 2) {
		Solve_2();
		return 0;
	}
}