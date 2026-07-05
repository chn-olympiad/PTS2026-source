#include <bits/stdc++.h>
using namespace std;

const int N = 1e5+10;
const int tN = 2010;
int c, n, m, u, v, s, t, ox, oy, r, tms[N], dep[N], fa[N][20], d[N];
vector<int> G[N], st[tN];
set<int> X, Y;

void funcA() {
	int x;
	for(int i = 1; i <= n; i++) {
		if(tms[i] == n - 1) x = i;
	}
	while(m--) {
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		X.clear();
		Y.clear();
		X.insert(s);
		if(ox) {
			X.insert(t);
			X.insert(x);
		}
		Y.insert(t);
		if(oy) {
			Y.insert(s);
			Y.insert(x);
		}
		int cnt = 0;
		for(auto p : X) {
			int rk;
			if(p == x) {
				for(auto q : Y) {
					rk = (q == x ? 1 : 2);
					if(rk <= r) ++cnt;
				}
			} else {
				for(auto q : Y) {
					if(q == p) rk = 1;
					else if(q == x) rk = 2;
					else rk = 3;
					if(rk <= r) ++cnt;
				}
			}
		}
		printf("%d\n", cnt);
	}
}

void dfs(int p, int f) {
	dep[p] = dep[f] + 1;
	for(auto to : G[p]) {
		if(to != f) {
			fa[to][0] = p;
			dfs(to, p);
		}
	}
}

int LCA(int x, int y) {
	if(dep[x] > dep[y]) swap(x, y);
	int d = dep[y] - dep[x];
	for(int i = 18; i >= 0; i--) {
		if((d >> i) & 1) y = fa[y][i];
	}
	if(x == y) return x;
	for(int i = 18; i >= 0; i--) {
		if(fa[x][i] != fa[y][i]) {
			x = fa[x][i];
			y = fa[y][i];
		}
	}
	return fa[x][0];
}

void func2() {
	dfs(1, 0);
	for(int i = 1; i <= 18; i++) {
		for(int j = 1; j <= n; j++)
			fa[j][i] = fa[fa[j][i - 1]][i - 1];
	}
	while(m--) {
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		if((!ox) && (!oy)) {
			if(s == t) puts("1");
			else puts("0");
		} else if((ox && (!oy)) || ((!ox) && oy))
			puts("1");
		else { // ox && oy
			int lca = LCA(s, t);
			printf("%d\n", dep[s] + dep[t] - 2 * dep[lca] + 1);
		}
	}
}

void dfs1(int p, int f) {
	for(auto to : G[p]) {
		if(to == f) continue;
		++d[p];
		dfs1(to, p);
	}
}

void dfs2(int p, int f) {
	if(!d[p]) {
		st[p].push_back(-1);
		return;
	}
	for(auto to : G[p]) {
		if(to == f) continue;
		dfs2(to, p);
		for(auto it : st[to])
			st[p].push_back(it - 1);
	}
}

bool check(int a) { // ¼ìÑé st[a] ÊÇ·ñ > st[t]
	int sza = st[a].size();
	int szt = st[t].size();
	int ed = min(sza, szt);
	for(int i = 0; i < ed; i++) {
		if((-st[a][i]) > (-st[t][i])) return true;
		else if((-st[a][i]) < (-st[t][i])) return false;
	}
	if(sza > szt) return true;
	return false;
}

void func5() {
	while(m--) {
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		memset(d, 0, sizeof(d));
		dfs1(s, 0);
		for(int i = 1; i <= n; i++)
			st[i].clear();
		dfs2(s, 0);
		for(int i = 1; i <= n; i++)
			sort(st[i].begin(), st[i].end());
		int rk = 1;
		for(int i = 1; i <= n; i++) {
			if(check(i)) ++rk;
		}
		if(rk <= r) puts("1");
		else puts("0");
	}
}

void func3() {
	memset(d, 0, sizeof(d));
	dfs1(1, 0);
	dfs(1, 0);
	vector<int> v;
	for(int i = 1; i <= n; i++) {
		if(!d[i]) v.push_back(i);
	}
	while(m--) {
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		if(s == t) {
			puts("1");
			continue;
		}
		int ma = 0;
		for(auto it : v) {
			int lca = LCA(it, s);
			ma = max(ma, dep[it] + dep[s] - 2 * dep[lca] + 1);
		}
		int lca = LCA(s, t);
		if(ma > dep[s] + dep[t] - 2 * dep[lca] + 1) puts("0");
		else puts("1");
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d", &c);
	scanf("%d", &n);
	for(int i = 1; i < n; i++) {
		scanf("%d%d", &u, &v);
		++tms[u], ++tms[v];
		G[u].push_back(v);
		G[v].push_back(u);
	}
	scanf("%d", &m);
	if(c <= 1) { // 4pts
		funcA();
		return 0;
	}
	if(c == 2) { // 4pts
		func2();
		return 0;
	}
	if(c == 3 || c == 4) {
		func3();
		return 0;
	}
	func5();
	return 0;
}
