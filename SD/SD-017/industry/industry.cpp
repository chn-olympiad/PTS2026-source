#include <bits/stdc++.h>
using namespace std;
const int N = 2e5 + 10;
int id, n, q, s, t, c1, c2, r;
int head[N], nxt[N], to[N], idx;
int fa[N], dep[N], top[N], siz[N];
int dfn[N], tim, son[N], rnk[N];
void add (int u, int v) {
	to[++idx] = v, nxt[idx] = head[u], head[u] = idx;
	to[++idx] = u, nxt[idx] = head[v], head[v] = idx;
}
void dfs1 (int u, int f) {
	fa[u] = f, siz[u] = 1;
	dep[u] = dep[f] + 1; 
	for (int i = head[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == f)
			continue;
		dfs1(v, u), siz[u] += siz[v];
		if (siz[v] > siz[son[u]])
			son[u] = v;
	}
}
void dfs2 (int u, int t) {
	dfn[u] = ++tim, top[u] = t;
	if (!son[u])
		return;
	dfs2(son[u], t);
	for (int i = head[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v != son[u] && v != fa[u])
			dfs2(v, u);
	}
}
void dfs3 (int u, int f) {
	int ok = 0;
	for (int i = head[u]; i; i = nxt[i])
		if (to[i] != f) {
			ok = 1;
			break;
		}
	if (!ok) {
		rnk[u] = 0;
		return;
	}
	int maxn = 0;
	for (int i = head[u]; i; i = nxt[i]) {
		int v = to[i];
		if (v == f)
			continue;
		dfs3(v, u), maxn = max(maxn, rnk[v]);
	}
	rnk[u] = maxn + 1;
}
void solve1 () {
	cin >> q;
	while (q--) {
		cin >> s >> t >> c1 >> c2 >> r;
		dfs3(s, 0);
		int ans = 1;
		for (int i = 1; i <= n; ++i)
			ans += (rnk[i] > rnk[t]);
		cout << (ans <= r) << endl;
	} 
}
int main () {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> id >> n;
	for (int i = 1, u, v; i < n; ++i)
		cin >> u >> v, add(u, v);
	if (id >= 5 && id <= 8)
		solve1();
	return 0;
}
