#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N = 1e5 + 10;
int n, m, rt;
int cnt[N];
vector <int> calc (bool ox, int s, int t) {
	vector <int> vec;
	if (ox == 0 || s == t) vec.push_back (s);
	else {
		vec.push_back (s), vec.push_back (t);
		if (s != rt && t != rt) vec.push_back (rt);
	}
	return vec;
}
void Solve1 () {
	cin >> n;
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v;
		cnt[u] ++, cnt[v] ++;
	}
	for (int i = 1; i <= n; ++i) {
		if (cnt[i] == n - 1) {
			rt = i;
			break;
		}
	}
	cin >> m;
	int s, t, ox, oy, r;
	while (m--) {
		cin >> s >> t >> ox >> oy >> r;
		vector <int> X, Y; LL ans = 0;
		X = calc (ox, s, t);
		Y = calc (oy, t, s);
		for (int i : X) {
			for (int j : Y) {
				if (i == j) ans ++;
				else {
					if (i == rt || j == rt) ans += (r >= 2);
					else ans += (r >= 3);
				}
			}
		}
		cout << ans << '\n';
	}
}
int son[N], siz[N], dep[N], top[N], fa[N];
vector <int> G[N];
void Dfs1 (int u, int Fa) {
	dep[u] = dep[Fa] + 1;
	siz[u] = 1;
	for (int v : G[u])
		if (v != Fa) {
			fa[v] = u; Dfs1 (v, u);
			siz[u] += siz[v];
			if (siz[v] > siz[son[u]]) son[u] = v;
		}
}
void Dfs2 (int u, int tp) {
	top[u] = tp;
	if (son[u]) Dfs2 (son[u], tp);
	for (int v : G[u])
		if (v != fa[u] && v != son[u])
			Dfs2 (v, v);
}
int lca (int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap (x, y);
		x = fa[top[x]];
	}
	if (dep[x] < dep[y]) return x;
	return y;
}
void Solve2 () {
	cin >> n;
	for (int i = 1, u, v; i < n; ++i) {
		cin >> u >> v;
		G[u].push_back (v);
		G[v].push_back (u);
	}
	Dfs1 (1, 0);
	Dfs2 (1, 1);
	cin >> m; int s, t, ox, oy, r;
	while (m--) {
		cin >> s >> t >> ox >> oy >> r;
		if (ox == 0 && oy == 0) cout << (s == t) << '\n';
		else if (ox + oy == 1) cout << 1 << '\n';
		else {
			int l = lca (s, t);
			cout << dep[s] + dep[t] - dep[l] * 2 + 1 << '\n';
		}
	}
}
int main () {
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);
	ios::sync_with_stdio (false);
	cin.tie (0); cout.tie (0);
	
	int C; cin >> C;
	if (C == 1)
		Solve1();
	else 
		Solve2 ();
	return 0;
}
