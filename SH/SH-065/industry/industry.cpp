#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 10;
int n, q, deg[N], d[N], f[N][30];
std::vector<int> G[N];
void solveA();
void solve2();
void solve34();
void dfs(int u, int fa);
int lca(int x, int y);
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c; scanf("%d", &c);
	if (c == 1) solveA();
	else if (c == 2) solve2();
	else if (c == 3 || c == 4) solve34();
	return 0;
}

void dfs(int u, int fa) {
	d[u] = d[fa] + 1;
	f[u][0] = fa;
	for (int i = 1; i < 20; i ++)
		f[u][i] = f[f[u][i - 1]][i - 1];
	for (auto v: G[u])
		if (v != fa) dfs(v, u);
}
int lca(int x, int y) {
	if (d[x] < d[y]) swap(x, y);
	for (int k = 19; k >= 0; k --)
		if (d[f[x][k]] >= d[y])
			x = f[x][k];
	if (x == y) return x;
	for (int k = 19; k >= 0; k --)
		if (f[x][k] != f[y][k])
			x = f[x][k], y = f[y][k];
	return f[x][0];
}
void solveA() {
	scanf("%d", &n);
	int rt = -1;
	for (int i = 1; i < n; i ++) {
		int u, v; scanf("%d %d", &u, &v);
		deg[u] ++; deg[v] ++;
		if (deg[u] > 1) rt = u;
		if (deg[v] > 1) rt = v;
		G[u].push_back(v); G[v].push_back(u);
	}
	//assert(rt != -1);
	scanf("%d", &q);
	std::set<int> X, Y;
	while (q--) {
		int s, t, ox, oy, r;
		scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
		X.clear(); Y.clear();
		if (ox == 0) X.insert(s);
		else {
			if (s == rt || t == rt) X.insert(s), X.insert(t);
			else X.insert(s), X.insert(t), X.insert(rt);
		}
		if (oy == 0) Y.insert(t);
		else {
			if (s == rt || t == rt) Y.insert(s), Y.insert(t);
			else Y.insert(s), Y.insert(t), Y.insert(rt);
		}
		int ans = 0;
		for (auto x: X) {
			for (auto y: Y) {
				int f = 0;
				if (x == y) f = 1;
				else if (x == rt) f = 2;
				else if (y == rt) f = 2;
				else f = 3;
				if (f <= r) ans ++;
			}
		}
		printf("%d\n", ans);
	}
}
void solve2() {
	scanf("%d", &n);
	for (int i = 1; i < n; i ++) {
		int u, v; scanf("%d %d", &u, &v);
		G[u].push_back(v); G[v].push_back(u);
	}
	dfs(1, 0);
	scanf("%d", &q);
	while (q--) {
		int s, t, ox, oy, r;
		scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
		if (ox == 0 && oy == 0) {
			if (s == t) printf("1\n");
			else printf("0\n");
		} else if (ox == 1 && oy == 0) {
			printf("1\n");
		} else if (ox == 0 && oy == 1) {
			printf("1\n");
		} else {
			printf("%d\n", d[s] + d[t] - 2 * d[lca(s, t)] + 1);
		}
	}
}
set<int> nei[N];
void solve34() {
	scanf("%d", &n);
	for (int i = 1; i < n; i ++) {
		int u, v; scanf("%d %d", &u, &v);
		if (u > v) swap(u, v);
		nei[u].insert(v);
		//G[u].push_back(v); G[v].push_back(u);
	}
	scanf("%d", &q);
	while (q--) {
		int s, t, ox, oy, r;
		scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
		if (s > t) swap(s, t);
		if (s == t) printf("1\n");
		else if (nei[s].count(t)) printf("1\n");
		else printf("0\n");
	}	
}
