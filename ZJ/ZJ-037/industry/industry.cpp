#include <bits/stdc++.h>
using namespace std;

vector<int> to[100005];
int dep[100005], p[100005][22];

void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	p[u][0] = fa;
	for (int i = 1; i < 20; i ++ ) p[u][i] = p[p[u][i - 1]][i - 1];
	for (int v : to[u]) {
		if (v == fa) continue;
		dfs(v, u);
	}
}

int lca(int x, int y) {
	if (dep[x] > dep[y]) swap(x, y);
	for (int i = 19; i >= 0; i -- )
		if (dep[p[y][i]] >= dep[x])
			y = p[y][i];
	if (x == y) return x;
	for (int i = 19; i >= 0; i -- )
		if (p[x][i] ^ p[y][i])
			x = p[x][i], y = p[y][i];
	return p[x][0];
}

int chk(int x, int y, int rt, int r) {
	if (x == y) return 1;
	if (x == rt) return (2 <= r);
	if (y == rt) return (2 <= r);
	return (3 <= r);
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	//freopen("industry.in", "r", stdin);
	int c;
	scanf("%d", &c);
	int n;
	scanf("%d", &n);
	vector<int> d(n + 5);
	for (int i = 1; i < n; i ++ ) {
		int a, b;
		scanf("%d%d", &a, &b);
		d[a] ++ , d[b] ++ ;
		to[a].push_back(b);
		to[b].push_back(a);
	}
	int rt = 0;
	for (int i = 1; i <= n; i ++ ) {
		if (d[i] == n - 1) {
			rt = i;
			break;
		}
	}
	if (c == 1) {
		int m;
		scanf("%d", &m);
		while (m -- ) {
			int s, t, ox, oy, r;
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			vector<int> S, T;
			if (ox == 0) {
				S.push_back(s);
			} else {
				S.push_back(s);
				if (s != t) S.push_back(t);
				if (rt != s && rt != t) S.push_back(rt);
			}
			if (oy == 0) {
				T.push_back(t);
			} else {
				T.push_back(s);
				if (s != t) T.push_back(t);
				if (rt != s && rt != t) T.push_back(rt);
			}
			int ans = 0;
			for (int u : S) {
				for (int v : T) {
					ans += chk(u, v, rt, r);
				}
			}
			printf("%d\n", ans);
		}
	} else if (c == 2) {
		dfs(1, 0);
		int m;
		scanf("%d", &m);
		while (m -- ) {
			int s, t, ox, oy, r;
			scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if (ox && oy) printf("%d\n", dep[s]+dep[t]-dep[lca(s, t)] * 2 + 1);
			else if (!ox && !oy && s != t) puts("0");
			else puts("1");
		}		
	} else if (c == 5 || c == 6) {
		//freopen("industry.in", "r", stdin);
		//bye facking oi
	}
	return 0;
}
