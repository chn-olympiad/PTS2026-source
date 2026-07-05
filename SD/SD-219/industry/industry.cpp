#include <bits/stdc++.h>
#define ll long long

using namespace std;

constexpr int N = 1e5 + 5;

int C, n, m, rt;
int in[N];
vector<int> v1, v2;
int x, y, ox, oy, r;

int edge_cnt;
int head[N];
struct Edge {
	int v, nxt;
} e[N << 1];

void add(int u, int v) {
	e[++edge_cnt].nxt = head[u];
	e[edge_cnt].v = v;
	head[u] = edge_cnt;
}

int sz[N], fa[N], dep[N], son[N], top[N];
struct Heavy_Chain {
	void dfs1(int u, int f) {
		sz[u] = 1, fa[u] = f, dep[u] = dep[f] + 1;
		for (int i = head[u]; i; i = e[i].nxt) {
			int v = e[i].v;
			if (v == f) continue;
			dfs1(v, u);
			sz[u] += sz[v];
			if (sz[v] > sz[son[u]]) son[u] = v;
		}
	}
	
	void dfs2(int u, int tp) {
		top[u] = tp;
		if (son[u]) dfs2(son[u], tp);
		for (int i = head[u]; i; i = e[i].nxt) {
			int v = e[i].v;
			if (v == fa[u] || v == son[u]) continue;
			dfs2(v, v);
		}
	}
	
	int lca(int x, int y) {
		while (top[x] != top[y]) {
			if (dep[top[x]] < dep[top[y]]) swap(x, y);
			x = fa[top[x]];
		}
		return dep[x] < dep[y] ? x : y;
	}
	
	vector<int> get(int x, int y) {
		int z = lca(x, y);
		vector<int> v;
		while (x != z) {
			v.push_back(x);
			x = fa[x];
		}
		while (y != z) {
			v.push_back(y);
			y = fa[y];
		}
		v.push_back(z);
		return v;
	}
} HC;

int chk1(int x, int y, int r, int rt) {
	if (x == rt) {
		if (y == rt) {
			return 1;
		} else {
			return r == 1 ? 0 : 1;
		}
	} else {
		if (y == x) {
			return 1;
		} else if (y == rt) {
			return r == 1 ? 0 : 1;
		} else {
			return r <= 2 ? 0 : 1;
		}
	}
}

void solve1() {
	int ans = 0;
	for (auto u : v1) {
		for (auto v : v2) {
			ans += chk1(u, v, r, rt);
		}
	}
	cout << ans << '\n';
}

int len[15];
int w[15][N << 2];
bool cmp(int x, int y) {
	for (int i = 1; i <= min(len[x], len[y]); ++i) {
		if (w[x][i] > w[y][i]) {
			return true;
		} else if (w[x][i] < w[y][i]) {
			return false;
		}
	}
	return len[x] > len[y];
}
struct Sub2 {
	vector<int> p;
	
	void get(int u, int fa, int pnt) {
		if (u != pnt) p.push_back(u);
		for (int i = head[u]; i; i = e[i].nxt) {
			int v = e[i].v;
			if (v == fa) continue;
			get(v, u, pnt);
		}
	}
	
	void dfs(int u, int fa) {
		for (int i = head[u]; i; i = e[i].nxt) {
			int v = e[i].v;
			if (v == fa) continue;
			dfs(v, u);
		}
		p.clear();
		get(u, fa, u);
		if (p.size() == 0) {
			len[u] = 2;
			w[u][1] = 2;
			w[u][2] = 1;
			return;
		}
		sort(p.begin(), p.end(), cmp);
		w[u][++len[u]] = 2;
		for (auto v : p) {
			for (int i = 1; i <= len[v]; ++i) {
				w[u][++len[u]] = w[v][i];
			}
		}
		w[u][++len[u]] = 1;
	}
	
	void solve() {
		memset(len, 0, sizeof(len));
		memset(w, 0, sizeof(w));
		dfs(x, 0);
		int cnt = 0;
		for (int i = 1; i <= n; ++i) {
			if (i == y) {
				++cnt;
			} else {
				cnt += cmp(i, y);
			}
		}
		cout << (cnt <= r) << '\n';
	}
} S2;

signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> C >> n;
	for (int i = 1; i < n; ++i) {
		int u, v;
		cin >> u >> v;
		add(u, v);
		add(v, u);
		++in[u], ++in[v];
	}
	
	HC.dfs1(1, 0);
	HC.dfs2(1, 1);
	
	rt = 1;
	for (int i = 1; i <= n; ++i) {
		if (in[i] > in[rt]) {
			rt = i;
		}
	}
	
	cin >> m;
	while (m--) {
		cin >> x >> y >> ox >> oy >> r;
//		cerr << "query: " << x << ' ' << y << ' ' << ox << ' ' << oy << ' ' << r << '\n';
//		cerr << "rt: " << rt << ' ' << in[rt] << '\n';
		if (C == 5 || C == 6 || C == 7 || C == 8) {
			S2.solve();
			continue;
		}
		if (C == 2) {
			if (ox == 1 && oy == 1) {
				cout << (dep[x] + dep[y] - 2 * dep[HC.lca(x, y)] + 1) << '\n';
			} else if (ox + oy == 1) {
				cout << 1 << '\n';
			} else if (ox + oy == 0) {
				cout << (x == y) << '\n';
			}
			continue;
		}
		vector<int>().swap(v1);
		vector<int>().swap(v2);
		if (ox == 0) {
			v1.push_back(x);
		} else {
			v1 = HC.get(x, y);
		}
		if (oy == 0) {
			v2.push_back(y);
		} else {
			v2 = HC.get(x, y);
		}
		assert(v1.size() < 5 && v2.size() < 5);
		if (C == 1) {
			solve1();
		}
//		exit(0);
	}
	
	return 0;
}
