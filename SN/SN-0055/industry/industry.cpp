#include<bits/stdc++.h>
using namespace std;
constexpr int N = 1e5 + 7;
int n;
vector<int> g[N];
int f[N], d[N], siz[N], hs[N];
void dfs1(const int u) {
	siz[u] = 1;
	for(const int v : g[u]) if(v != f[u]) {
		f[v] = u, d[v] = d[u] + 1, dfs1(v), siz[u] += siz[v];
		if(siz[v] > siz[hs[u]]) hs[u] = v;
	}
}
int tp[N], tim, dfn[N], id[N];
void dfs2(const int u) {
	id[dfn[u] = ++tim] = u;
	if(hs[u]) tp[hs[u]] = tp[u], dfs2(hs[u]);
	for(const int v : g[u])
		if(v != f[u] && v != hs[u]) tp[v] = v, dfs2(v);
}
int lca(int u, int v) {
	while(tp[u] != tp[v]) dfn[u] > dfn[v] ? u = f[tp[u]] : v = f[tp[v]];
	return dfn[u] < dfn[v] ? u : v;
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int C; cin >>C;
	cin >>n;
	for(int i = 2, u, v; i <= n; ++i) cin >>u >>v, g[u].push_back(v), g[v].push_back(u);
	dfs1(1), tp[1] = 1, dfs2(1);
	int T; cin >>T;
	while(T--) {
		int s, t, r;
		bool x, y;
		cin >>s >>t >>x >>y >>r;
		if(!x && !y) cout <<(r == 1 ? (s == t) : (d[s] + d[t] - d[lca(s, t)] * 2) < r) <<'\n';
		else if(x && y) cout <<1LL * (d[s] + d[t] - d[lca(s, t)] * 2 + 1) * r <<'\n';
		else cout <<r <<'\n';
	}
	return 0;
}
