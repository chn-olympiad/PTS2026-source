#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int maxn = 1e5 + 5, maxlg = 20;

int c, n, m;

int cnt[maxn];

int ecnt, head[maxn];

struct Edge {
	int nxt, to;
} edge[maxn << 1];

inline void add(int from, int to) {
	edge[++ecnt] = {head[from], to};
	head[from] = ecnt;
	return;
}

int read() {
	int k = 0, f = 1;
	char c = getchar();
	while(c < '0' || '9' < c) f = (c == '-') ? -1 : 1, c = getchar();
	while('0' <= c && c <= '9') k = k * 10 + c - '0', c = getchar();
	return k * f; 
}

bitset <maxn> is_leaf;

bool is_leafs, is_leaft;

int fa[maxn][maxlg], dep[maxn];

void dfs(int x, int father) {
	fa[x][0] = father;
	dep[x] = dep[father] + 1;
	for(int i = 1; (1 << i) <= dep[x]; i++)
		fa[x][i] = fa[fa[x][i - 1]][i - 1];
	int cnt = 0;
	for(int i = head[x]; i; i = edge[i].nxt) {
		int to = edge[i].to;
		cnt++;
		if(to != father) dfs(to, x);
	}
	is_leaf[x] = (cnt == 1);
	return;
}

int lca(int x, int y) {
	if(dep[x] < dep[y]) swap(x, y);
	for(int i = 19; ~i; i--)
		if(dep[fa[x][i]] >= dep[y])
			x = fa[x][i];
	if(x == y) return x;
	for(int i = 19; ~i; i--) {
		if(fa[x][i] != fa[y][i]) {
			x = fa[x][i];
			y = fa[y][i];
		}
	}
	return fa[x][0];
}

void solve2(int s, int t, int ox, int oy) {
	int val = dep[s] + dep[t] - 2 * dep[lca(s, t)];
	if(!ox || !oy) {
		if(!is_leaf[t]) puts("0");
		else {
			if(ox) printf("%d\n", val);
			else puts("1");
		}
	}
	else {
		if(ox) {
			if(!is_leafs && !is_leaft) puts("0");
			else if(is_leafs && is_leaft) printf("%d\n", val * 2);
			else printf("%d\n", val);
		}
	}
	return;
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	c = read(), n = read();
	int u, v;
	for(int i = 1; i < n; i++) {
		u = read(), v = read();
		add(u, v), add(v, u);
	}
	dfs(1, 0);
	m = read();
	int s, t, ox, oy, r;
	while(m--) {
		s = read(), t = read(), ox = read(), oy = read(), r = read();
		if(s == t) {
			printf("%d\n", (r == n));
			continue;
		}
		else if(c == 2) solve2(s, t, ox, oy);
		else cout << "0\n";
	}
	return 0;
}