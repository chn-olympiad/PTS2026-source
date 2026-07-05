#include <bits/stdc++.h>

using namespace std;

int c;
int n, m;
int rt;
vector<int> Fa;
vector<vector<int>> se[30][30];
vector<int> e[100010];
int p[30][30];
int Rk[30][30];
int pa[100010][18];
int dep[100010];

void dfs_sub2(int u, int fa) {
	dep[u] = dep[fa] + 1;
	pa[u][0] = fa;
	for (int i = 1; i <= 17; ++i) {
		pa[u][i] = pa[pa[u][i - 1]][i - 1];
	}
	
	for (auto v : e[u]) {
		if (v != fa) {
			dfs_sub2(v, u);
		}
	}
}

int LCA(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	
	for (int i = 17; i >= 0; --i) {
		if (dep[pa[u][i]] >= dep[v]) u = pa[u][i];
	}
	
	if (u == v) return u;
	
	for (int i = 17; i >= 0; --i) {
		if (pa[u][i] != pa[v][i]) {
			u = pa[u][i];
			v = pa[v][i];
		}
	}
	
	return pa[u][0];
}

void dfs(int u, int fa) {
	Fa.push_back(u);
	
	int son = 0;
	for (auto v : e[u]) {
		if (v != fa) {
			++son;
			dfs(v, u);
		}
	}
	Fa.pop_back();
	
	if (son == 0) {
		se[rt][u].push_back({});
	}
	
	for (auto v : Fa) {
		for (auto t : se[rt][u]) {
			se[rt][v].push_back(t);
			se[rt][v].back().push_back(1);
		}
	}
}

bool check(int x, int y, int r) {
	if (x == y) return true;
	if (e[x].size() == (n - 1)) {
		return r >= 2;
	} else {
		if (e[y].size() == (n - 1)) {
			return r >= 2;
		}
		
		return r >= 3;
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cin >> c >> n;
	for (int i = 1; i < n; ++i) {
		int u, v; cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	
	if (c == 1) {
		int id = 0;
		for (int i = 1; i <= n; ++i) {
			if (e[i].size() == (n - 1)) {
				id = i;
				break;
			}
		}

		cin >> m;
		for (int i = 1; i <= m; ++i) {
			int s, t, opt1, opt2, r;
			cin >> s >> t >> opt1 >> opt2 >> r;
			
//			if (i == 265) {
//				cerr << s << ' ' << t << ' ' << opt1 << ' ' << opt2 << ' ' << r << ' ' << id << endl;
//			}

			vector<int> path;
			if (s == t) path.push_back(s);
			else {
				path.push_back(s);
				path.push_back(t);
				if (s != id && t != id) path.push_back(id);
			}
			
			vector<int> a, b;
			if (opt1) a = path;
			else a.push_back(s);
			
			if (opt2) b = path;
			else b.push_back(t);
			
			int ans = 0;
			for (auto u : a) {
				for (auto v : b) {
					ans += check(u, v, r);
				}
			}
			
			cout << ans << "\n";
		}

		return 0;
	}
	
	if (c == 2) {
		dfs_sub2(1, 0);
		
		cin >> m;
		for (int i = 1; i <= m; ++i) {
			int s, t, opt1, opt2, r;
			cin >> s >> t >> opt1 >> opt2 >> r;

			if (opt1 && opt2) cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << "\n";
			else if (opt1 != opt2) cout << 1 << "\n";
			else cout << (s == t) << "\n";
		}

		return 0;
	}

	for (rt = 1; rt <= n; ++rt) {
		dfs(rt, 0);
		
		for (int i = 1; i <= n; ++i) sort(se[rt][i].begin(), se[rt][i].end()), reverse(se[rt][i].begin(), se[rt][i].end());

		for (int i = 1; i <= n; ++i) p[rt][i] = i;
		sort(p[rt] + 1, p[rt] + 1 + n, [&](int i, int j) {
			return se[rt][i] > se[rt][j];
		});
		
		for (int i = 1; i <= n; ++i) {
			int l = i;
			while (i + 1 <= n && se[rt][p[rt][i]] == se[rt][p[rt][i + 1]]) {
				++i;
			}

			for (int j = l; j <= i; ++j) {
				Rk[rt][p[rt][j]] = l; 
			}
		}
		
//		for (int i = 1; i <= n; ++i) cout << p[rt][i] << ' ';
//		cout << endl;
	}
	
	cin >> m;
	for (int i = 1; i <= m; ++i) {
		int s, t, opt1, opt2, r;
		
		cin >> s >> t >> opt1 >> opt2 >> r;
		
		if (Rk[s][t] <= r) cout << 1 << "\n";
		else cout << 0 << "\n"; 
	}

	return 0;
} 
