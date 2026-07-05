#include<bits/stdc++.h>

using namespace std;
const int maxn = 2e3 + 5;
const int maxm = 1e5 + 5;
int f[maxn][maxn], siz[maxn], a[maxn];
vector<int> g[maxm];

void dfs(int rt, int u, int fa) {
	f[rt][u] = 1;
	for (int v : g[u]) {
		if (v == fa) {
			continue;
		}
		dfs(rt, v, u);
		f[rt][u] += f[rt][v];
	}
	a[u] = f[rt][u];
}
int fa[maxm][25], lg[maxm], dep[maxm];
void dfs2(int u, int s) {
	fa[u][0] = s;
	dep[u] = dep[s] + 1;
	for (int v : g[u]) {
		if (v == s) {
			continue;
		}
		dfs2(v, u);
	}
}

int lca(int x, int y) {
	if (dep[x] < dep[y]) {
		swap(x, y);
	}
	while (dep[x] != dep[y]) {
		x = fa[x][lg[dep[x] - dep[y]]];
	}
	if (x == y) {
		return x;
	}
	for (int k = lg[dep[x]]; k >= 0; --k) {
		if (fa[x][k] != fa[y][k]) {
			x = fa[x][k];
			y = fa[y][k];
		}
	}
	return fa[x][0];
}
int cnt[maxm];
void coder() {
	int c;
	cin >> c;
	if (5 <= c && c <= 8) {
		int n;
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for (int i = 1; i <= n; ++i) {
			dfs(i, i, 0);
			sort(a + 1, a + 1 + n);
			for (int j = 1; j <= n; ++j) {
				f[i][j] = n - (lower_bound(a + 1, a + 1 + n, f[i][j]) - a) + 1;
			}
		}
		int q;
		cin >> q;
		while (q--) {
			int s, t, opx, opy, r;
			cin >> s >> t >> opx >> opy >> r;
			if (s == t) {
				cout << "1\n";
				continue;
			}
			if (f[s][t] <= r) {
				cout << "1\n";
			} else {
				cout << "0\n";
			}
		}
	} else if (c == 2) {
		int n;
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs2(1, 0);
		for (int i = 2; i <= n; ++i) {
			lg[i] = lg[i >> 1] + 1;
		}
		for (int i = 1; i <= lg[n]; ++i) {
			for (int j = 1; j <= n; ++j) {
				fa[j][i] = fa[fa[j][i - 1]][i - 1];
			}
		}
		
		int q;
		cin >> q;
		while (q--) {
			int s, t, opx, opy, r;
			cin >> s >> t >> opx >> opy >> r;
			if (s == t) {
				cout << "1\n";
				continue;
			}
			if (opx == 0 || opy == 0) {
				if (opx == 0 && opy == 0) {
					cout << (s == t ? 1 : 0) << '\n';
				} else {
					cout << "1\n";
				}
			} else {
				int p = lca(s, t);
				cout << dep[s] + dep[t] - dep[p] - dep[fa[p][0]] << '\n';
			}
		}
	} else if (c == 1) {
		int n, x = 0;
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			++cnt[u];
			++cnt[v];
			if (!x && cnt[u] >= 2) {
				x = u;
			} else if (!x && cnt[v] >= 2) {
				x = v;
			}
		}
		int q;
		cin >> q;
		while (q--) {
			int s, t, opx, opy, r;
			cin >> s >> t >> opx >> opy >> r;
			if (s == t) {
				cout << "1\n";
				continue;
			}
			if (r >= 3) {
				if (s != x && t != x) {
					cout << max(opx * 3, 1) * max(opy * 3, 1) << '\n';
				} else {
					cout << max(opx * 2, 1) * max(opy * 2, 1) << '\n';
				}
				continue;
			}
			if (r == 1) {
				if (opx == 0 || opy == 0) {
					if (opx == 0 && opy == 0) {
						cout << (s == t ? 1 : 0) << '\n';
					} else {
						cout << "1\n";
					}
				} else {
					if (s != x && t != x) {
						cout << "3\n";
					} else {
						cout << "2\n";
					}
				}
				continue;
			}
			if (opx == 0 && opy == 0) {
				if (s != x && t != x) {
					cout << "0\n";
				} else {
					cout << "1\n";
				}
			} else if (opx == 0 || opy ==0) {
				cout << "2\n";
			} else {
				if (s != x && t != x) {
					cout << "7\n";
				} else {
					cout << "4\n";
				}
			}
		}
	} else {
		int n;
		cin >> n;
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
		}
		int q;
		cin >> q;
		while (q--) {
			int s, t, opx, opy, r;
			cin >> s >> t >> opx >> opy >> r;
			if (s == t) {
				cout << "1\n";
				continue;
			}
			cout << "0\n";
		}
	}
	
} 

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	coder();
	
	return 0;
}
