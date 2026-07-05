#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int c;

namespace sub1 {
	const int M = 4005;

	int n, m, cnt, frt[M], rt[M], id[M][M];

	vector<int> E[M];
	bitset<M> vis;

	inline void build(int u);
	inline int cmp(int p, int q);

	vector<int> F[M];

	inline void build(int p) {
		int fa = frt[p], u = rt[p];
		for (auto v: E[u]) {
			if (v == fa) {
				continue;
			}
			F[p].emplace_back(id[u][v]);
		}
		stable_sort(F[p].begin(), F[p].end(), [&](int u, int v) {
			return cmp(u, v) == 1;
		});
	}

	int res[M][M];

	inline int cmp(int p, int q) {
		if (res[p][q] != -2) {
			return res[p][q];
		}
		if (!vis[p]) {
			build(p);
			vis[p] = 1;
		}
		if (!vis[q]) {
			build(q);
			vis[q] = 1;
		}
		int x = 0;
		for (int i = 0; i < (int)min(F[p].size(), F[q].size()); ++i) {
			int s = cmp(F[p][i], F[q][i]);
			if (s != 0) {
				x = s;
				break;
			}
		}
		if (x == 0) {
			if (F[p].size() < F[q].size()) {
				x = -1;
			} else if (F[p].size() > F[q].size()) {
				x = 1;
			}
		}
		return res[p][q] = x;
	}

	inline void dfs0(int fa, int u, int v, int &x) {
		if (u == v) {
			x = fa;
			return;
		}
		for (auto w: E[u]) {
			if (w == fa) {
				continue;
			}
			dfs0(u, w, v, x);
		}
	}

	inline void dfs(int fa, int u, int p, int &rk) {
		if (cmp(id[fa][u], p) == 1) {
			++rk;
		}
		for (auto v: E[u]) {
			if (v == fa) {
				continue;
			}
			dfs(u, v, p, rk);
		}
	}

	inline void solve() {
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			E[u].emplace_back(v);
			E[v].emplace_back(u);
			id[u][v] = ++cnt;
			frt[cnt] = u;
			rt[cnt] = v;
			id[v][u] = ++cnt;
			frt[cnt] = v;
			rt[cnt] = u;
		}
		for (int i = 1; i <= cnt; ++i) {
			for (int j = 1; j <= cnt; ++j) {
				res[i][j] = -2;
			}
		}
		cin >> m;
		while (m--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (s == t) {
				cout << "1\n";
				continue;
			}
			int rk = 2;
			int f0 = 0;
			dfs0(0, s, t, f0);
			int p = id[f0][t];
			for (auto v: E[s]) {
				dfs(s, v, p, rk);
			}
			if (rk <= r) {
				cout << "1\n";
			} else {
				cout << "0\n";
			}
		}
	}
}

namespace sub2 {
	vector<int> E[N];

	int n, m, fa[N], dfn[N], dep[N], tot;
	pair<int, int> f[N][20];

	inline void dfs(int u) {
		dfn[u] = ++tot;
		dep[u] = dep[fa[u]] + 1;
		for (auto v: E[u]) {
			if (v == fa[u]) {
				continue;
			}
			fa[v] = u;
			dfs(v);
		}
	}

	inline void init() {
		dfs(1);
		for (int i = 1; i <= n; ++i) {
			f[dfn[i]][0] = make_pair(dep[i], i);
		}
		for (int j = 1; j < 20; ++j) {
			for (int i = 1; i + (1 << j) - 1 <= n; ++i) {
				f[i][j] = min(f[i][j - 1], f[i + (1 << (j - 1))][j - 1]);
			}
		}
	}

	inline int lca(int u, int v) {
		if (u == v) {
			return u;
		}
		u = dfn[u], v = dfn[v];
		if (u > v) {
			swap(u, v);
		}
		int d = __builtin_clz(v - u) ^ 31;
		return fa[min(f[u + 1][d], f[v - (1 << d) + 1][d]).second];
	}

	inline int dis(int u, int v) {
		return dep[u] + dep[v] - (dep[lca(u, v)] << 1);
	}

	inline void solve() {
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			E[u].emplace_back(v);
			E[v].emplace_back(u);
		}
		init();
		cin >> m;
		while (m--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox == 0) {
				if (oy == 0) {
					cout << (s == t) << "\n";
				} else {
					cout << "1\n";
				}
			} else {
				if (oy == 0) {
					cout << "1\n";
				} else {
					cout << dis(s, t) + 1 << "\n";
				}
			}
		}
	}
}

namespace sub3 {
	int n, m, d[N], rt;

	inline vector<int> get_path(int u, int v) {
		if (u == v) {
			return vector<int>{u};
		}
		if (u == rt || v == rt) {
			return vector<int>{u, v};
		}
		return vector<int>{u, rt, v};
	}

	inline int get_rk(int u, int v) {
		if (u == v) {
			return 1;
		}
		if (u == rt || v == rt) {
			return 2;
		}
		return 3;
	}

	inline void solve() {
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			++d[u], ++d[v];
		}
		rt = max_element(d + 1, d + n + 1) - d;
		cin >> m;
		while (m--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector<int> p0 = get_path(s, t);
			vector<int> p, q;
			if (ox == 0) {
				p = vector<int>{s};
			} else {
				p = p0;
			}
			if (oy == 0) {
				q = vector<int>{t};
			} else {
				q = p0;
			}
			int ans = 0;
			for (auto u: p) {
				for (auto v: q) {
					ans += (get_rk(u, v) <= r);
				}
			}
			cout << ans << "\n";
		}
	}
}

int main() {
	assert(freopen("industry.in", "r", stdin));
	assert(freopen("industry.out", "w", stdout));
	cin.tie(nullptr) -> sync_with_stdio(false);
	cin >> c;
	if (c == 1) {
		sub3::solve();
		return 0;
	}
	if (c == 2) {
		sub2::solve();
		return 0;
	}
	if (5 <= c && c <= 8) {
		sub1::solve();
		return 0;
	}
	return 0;
}
