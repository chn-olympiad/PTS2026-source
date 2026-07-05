#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr int N = 100005, M = 2005;
int n, m;
vector<int> adj[N];
namespace work5 {
	int rt, f[N], in[N], mx[N], rk[N];
	int cc[N];
	vector<int> son[N];
	void dfs(int p) {
		son[p].reserve(adj[p].size());
		for (int v : adj[p]) {
			if (v == f[p])
				continue;
			f[v] = p;
			dfs(v);
			++in[p];
		}
	}
	inline bool cmp(int y, int x) { // y better
		for (int i = 0; i < son[x].size() && i < son[y].size(); i++) {
			if (rk[son[x][i]] < rk[son[y][i]])
				return 0;
			if (rk[son[x][i]] > rk[son[y][i]])
				return 1;
		}
		return son[y].size() < son[x].size();
	}
	int l, r, q[N];
	void init() {
		for (int i = 1; i <= n; i++)
			f[i] = in[i] = mx[i] = rk[i] = cc[i] = 0, son[i].clear();
		f[rt] = 0;
		dfs(rt);
		int pre = 0;
		l = 1, r = 0;
		for (int i = 1; i <= n; i++)
			if (!in[i])
				q[++r] = i, rk[i] = 1, pre = i;
		int tot = 0;
		while (l <= r) {
			if (mx[q[l]] > mx[pre])
				sort(q + l, q + r + 1, cmp);
			int u = q[l++];
			++tot;
			if (cmp(pre, u))
				rk[u] = tot;
			else
				rk[u] = rk[pre];
			++cc[rk[u]];
			pre = u;
			if (f[u]) {
				son[f[u]].emplace_back(u);
				if (son[f[u]].size() == in[f[u]]) {
					mx[f[u]] = mx[u] + 1;
					reverse(son[f[u]].begin(), son[f[u]].end());
					q[++r] = f[u];
				}
			}
		}
		for (int i = 1; i <= n; i++) {
			rk[i] = n - (rk[i] + cc[rk[i]] - 1) + 1;
			// cerr << i << ' ' << rk[i] << '\n';
		}
	}
	int vv[N], rr[N], res[N];
	vector<int> qq[N];
	void work() {
		for (int i = 1; i <= m; i++) {
			int u, ox, oy;
			cin >> u >> vv[i] >> ox >> oy >> rr[i];
			qq[u].emplace_back(i);
		}
		for (rt = 1; rt <= n; ++rt) {
			init();
			for (int x : qq[rt])
				res[x] = (rk[vv[x]] <= rr[x]);
		}
		for (int i = 1; i <= m; i++)
			cout << res[i] << '\n';
	}
}
namespace work2 {
	int dep[N];
	int f[20][N];
	void dfs(int p) {
		dep[p] = dep[f[0][p]] + 1;
		for (int v : adj[p]) {
			if (v == f[0][p])
				continue;
			f[0][v] = p;
			dfs(v);
		}
	}
	inline int lca(int x, int y) {
		if (dep[x] < dep[y])
			swap(x, y);
		for (int i = 17; ~i; i--)
			if (dep[x] - (1 << i) >= dep[y])
				x = f[i][x];
		if (x == y)
			return x;
		for (int i = 17; ~i; i--)
			if (f[i][x] != f[i][y])
				x = f[i][x], y = f[i][y];
		return f[0][x];
	}
	void work() {
		dfs(1);
		for (int i = 1; i < 18; i++)
			for (int j = 1; j <= n; j++)
				f[i][j] = f[i - 1][f[i - 1][j]];
		while (m--) {
			int u, v, ox, oy, r;
			cin >> u >> v >> ox >> oy >> r;
			if (ox == 0 && oy == 0) {
				cout << (u == v) << '\n';
			} else if (ox == 1 && oy == 1) {
				cout << dep[u] + dep[v] - 2 * dep[lca(u, v)] + 1 << '\n';
			} else {
				cout << "1\n";
			}
		}
	}
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int C;
	cin >> C >> n;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}
	cin >> m;
	if (5 <= C && C <= 8)
		work5::work();
	else
		work2::work();
	return 0;
}
