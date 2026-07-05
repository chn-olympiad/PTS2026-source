#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned ll;
using db = double;
using ldb = long db;

const int N = 1e5 + 5, LG = 20, M = 2005;
int c, n, m, d[N], rt, dep[N], f[N][LG], F[M][M], h[N];
vector<int> e[N], v[N];

void dfs1(int u, int fa) {
	dep[u] = dep[fa] + 1, f[u][0] = fa;
	for (int i = 1; i < LG; ++i)
		f[u][i] = f[f[u][i - 1]][i - 1];
	for (int v : e[u]) if (v != fa) dfs1(v, u);
}

void dfs2(int u, int fa) {
	h[u] = 1;
	for (int v : e[u])
		if (v != fa) {
			dfs2(v, u);
			h[u] = max(h[u], h[v] + 1);
		}
	v[h[u]].push_back(u);
}

int lca(int x, int y) {
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = LG - 1; i >= 0; --i)
		if (dep[f[x][i]] >= dep[y])
			x = f[x][i];
	if (x == y) return x;
	for (int i = LG - 1; i >= 0; --i)
		if (f[x][i] != f[y][i])
			x = f[x][i], y = f[y][i];
	return f[x][0];
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> c >> n;
	if (c == 1) {
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			++d[u], ++d[v];
		}
		for (int i = 1; i <= n; ++i)
			if (d[i] == n - 1)
				rt = i;
//		cout << rt << '\n';
		cin >> m;
		for (int i = 1, s, t, ox, oy, r; i <= m; ++i) {
			cin >> s >> t >> ox >> oy >> r;
			int ns = s, nt = t;
			while (ns != nt) {
				if (ns != rt) ns = rt;
				else if (nt != rt) nt = rt;
			}
			set<int> st;
			st.insert(s), st.insert(t);
			st.insert(ns), st.insert(nt);
			vector<int> a, X, Y;
			for (int x : st)
				a.push_back(x);
			if (ox) X = a;
			else X.push_back(s);
			if (oy) Y = a;
			else Y.push_back(t);
			int res = 0;
//			cout << (X.size()) << ' ' << (Y.size()) << '\n';
			for (int x : X)
				for (int y : Y) {
					int f = 0;
					if (x == y) f = 1;
					else if (x == rt || y == rt) f = 2;
					else f = 3;
					res += f <= r;
				}
			cout << res << '\n';
		}
	} else if (c == 2) {
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs1(1, 0);
		cin >> m;
		for (int i = 1, s, t, ox, oy, r; i <= m; ++i) {
			cin >> s >> t >> ox >> oy >> r;
			if (ox && oy) {
				int l = lca(s, t);
				cout << dep[s] + dep[t] - dep[l] * 2 + 1 << '\n'; 
			} else if (ox || oy) cout << "1\n";
			else cout << (s == t) << '\n';
		}
	} else if (5 <= c && c <= 8) {
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for (int rt = 1; rt <= n; ++rt) {
			for (int i = 1; i <= n; ++i) v[i].clear();
			dfs2(rt, 0);
			int tot = 0;
			for (int i = n; i; --i) {
				vector<pair<vector<int>, int>> vec;
				for (int x : v[i]) {
					vector<int> a;
					for (int y : e[x])
						if (F[rt][y])
							a.push_back(F[rt][y]);
					sort(a.begin(), a.end());
					vec.push_back({ a, x });
				}
				sort(vec.begin(), vec.end());
				for (int i = 0; i < (int)vec.size(); ++i) {
					int x = vec[i].second;
					F[rt][x] = ++tot;
				}
			}
		}
		cin >> m;
		for (int i = 1, s, t, ox, oy, r; i <= m; ++i) {
			cin >> s >> t >> ox >> oy >> r;
			cout << (F[s][t] <= r) << '\n';
		}
	}
	return 0;
}
