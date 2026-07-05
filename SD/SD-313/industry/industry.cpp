#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read() {
	char c = getchar();
	int x = 0, f = 1;
	while(!isdigit(c)) {
		if(c == '-')
			f = -1;
		c = getchar();
	}
	while(isdigit(c)) {
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * f;
}
const int N = 1e5 + 5;
int c, n, m, s, t, ox, oy, r;
int root; 
int fa[N], siz[N], top[N], son[N], dep[N];
vector<int> e[N], X, Y;
void dfs1(int u, int fath) {
	siz[u] = 1;
	fa[u] = fath;
	dep[u] = dep[fath] + 1;
	for(int v : e[u]) {
		if(v == fath) continue;
		dfs1(v, u);
		siz[u] += siz[v];
		if(siz[son[u]] < siz[v])
			son[u] = v;
	}
}
void dfs2(int u, int topx) {
	top[u] = topx;
	if(!son[u]) return ;
	dfs2(son[u], topx);
	for(int v : e[u])
		if(v != fa[u] && v != son[u])
			dfs2(v, v);
}
int lca(int u, int v) {
	while(top[u] != top[v]) {
		if(dep[top[u]] < dep[top[v]])
			swap(u, v);
		u = fa[top[u]];
	}
	return dep[u] < dep[v] ? u : v;
}
int d(int u, int v) {
	return dep[u] + dep[v] - dep[lca(u, v)] * 2 + 1;
}
void solve() {
	X.clear(), Y.clear();
	ll cnt = 0;
	s = read(), t = read(), ox = read(), oy = read(), r = read();
	if(c == 1) {
		if(ox == 0)
			X.push_back(s);
		else {
			X.push_back(s);
			if(s != t) X.push_back(t);
			if(s != root && t != root && s != t) X.push_back(root);
		}
		if(oy == 0)
			Y.push_back(t);
		else {
			Y.push_back(t);
			if(s != t) Y.push_back(s);
			if(s != root && t != root && s != t) Y.push_back(root);
		}
		for(int si : X) {
			for(int ti : Y) {
				if(si == ti) 
					cnt += (r >= 1);
				else if(si == root && ti != root)
					cnt += (r >= 2);
				else if(si != root && ti == root && s != t)
					cnt += (r >= 2);
				else if(si != root && ti != root && ti != si)
					cnt += (r >= 3);
			}
		}
		cout << cnt << '\n';
	}
	if(c == 2) {
		if(oy) cout << (ox ? d(s, t) : 1) << '\n';
		else cout << (ox ? 1 : 0) << '\n';
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	c = read(), n = read();
	for(int i = 1; i < n; ++i) {
		int u = read(), v = read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs1(1, 0);
	dfs2(1, 1);
	if(c == 1) {
		for(int i = 1; i <= n; ++i)
			if(int(e[i].size()) == n - 1)
				root = i;		
	}
	m = read();
	while(m--)
		solve();
	return 0;
}
