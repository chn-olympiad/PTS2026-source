#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 2e5 + 5;

int n, m, c, deg[maxn], rt;
int d[maxn], f[maxn][20];
vector<int> g[maxn];

void dfs(int u, int fa) {
	d[u] = d[fa] + 1;
	f[u][0] = fa;
	for (int i = 1; i <= 18; ++i)
		f[u][i] = f[f[u][i - 1]][i - 1];
	for (int v : g[u]) 
		if (v != fa) dfs(v, u);
}

int lca(int x, int y) {
	if (d[x] < d[y]) swap(x, y);
	for (int i = 18; i >= 0; --i)
		if (d[f[x][i]] >= d[y]) x = f[x][i];
	if (x == y) return x;
	for (int i = 18; i >= 0; --i)
		if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
	return f[x][0];
}

void solve1(int s, int t, int ox, int oy, int r) {
	int ans = 0;
	if (ox == 0) {
		if (s == t || oy == 1) {
			ans++;
		}
	} else {
		if (oy == 1) ans += d[s] + d[t] - d[lca(s, t)] * 2 + 1;
		else ans++;
	}
	cout << ans << '\n';
}

void solve2(int s, int t, int ox, int oy, int r) {
	vector<int> V = {s}, X = {s}, Y = {t};
	if (s != t) {
		V.push_back(t);
		if (s != rt && t != rt) {
			V.push_back(rt);
		}
	}
	if (ox) X = V;
	if (oy) Y = V;
	int ans = 0;
	for (int x : X) {
		for (int y : Y) {
			int f;
			if (x == rt) {
				f = (y == x) ? 1 : 2; 
			} else if (y == x) {
				f = 1;
			} else {
				f = (y == rt) ? 2 : 3; 
			}
			if (f <= r) ++ans;
		}
	}
	cout << ans << '\n';
}

int ff[15][15], srt[15];
int mp[15][15], eq[15][15];
vector<int> son[maxn];

bool cmp(int x, int y) {
	if (mp[x][y] >= 0) return mp[x][y];
	int p = son[x].size(), q = son[y].size();
	for (int i = 0, ed = min(p, q); i < ed; ++i) {
		if (cmp(son[x][i], son[y][i])) return (mp[x][y] = 1);
		if (cmp(son[y][i], son[x][i])) return (mp[x][y] = 0);
	}
	return (mp[x][y] = p > q);
}

bool check(int x, int y) {
	if (x > y) swap(x, y);
	if (eq[x][y] >= 0) return eq[x][y];
	int p = son[x].size(), q = son[y].size();
	if (p != q) return (eq[x][y] = 0);
	for (int i = 0; i < p; ++i)
		if (!check(son[x][i], son[y][i])) return (eq[x][y] = 0);
	return (eq[x][y] = 1);
}

void dfs1(int u, int fa) {
	for (int v : g[u]) {
		if (v != fa) {
			dfs1(v, u);
			son[u].push_back(v);
		}
	}
	sort(son[u].begin(), son[u].end(), cmp);
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	
	cin >> c >> n;
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
		deg[v]++; deg[u]++;
	}
	cin >> m;
	int s, t, ox, oy, r;
	dfs(1, 0);
	if (c <= 1) {
		for (int i = 1; i <= n; ++i)
			if (deg[i] > 1) rt = i; 
	} else if (n <= 10) {
		for (int i = 1; i <= n; ++i) {
			memset(mp, -1, sizeof(mp));
			memset(eq, -1, sizeof(eq));
			for (int j = 1; j <= n; ++j) son[j].clear();
			dfs1(i, 0);
			for (int j = 1; j <= n; ++j) srt[j] = j;
			sort(srt + 1, srt + n + 1, cmp);
			int r = 1;
			for (int j = 1; j <= n; ++j) {
				if (j > 1 && !check(srt[j], srt[j - 1])) ++r;
				ff[i][srt[j]] = r; 
//				cout << "f " << i << ' ' << srt[j] << ' ' << r << endl; 
			}
		}
	}
	while (m--) {
		cin >> s >> t >> ox >> oy >> r;
		if (c <= 1) {
			solve2(s, t, ox, oy, r);
		} else if (c <= 2) {
			solve1(s, t, ox, oy, r);
		} else if (n <= 10) {
			cout << (ff[s][t] <= r) << '\n'; 
		} else {
			cout << "0\n";
		}
	}
	
	cout.flush(); 
	fclose(stdin); fclose(stdout);
	return 0;
}

// 12:30 end 16pts
