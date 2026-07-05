#include <bits/stdc++.h>
using namespace std;

int c, n, m;
vector<int> g[100005];
struct opr { int s, t, ox, oy, r; } e[100005];

namespace Sub1 {
	int x = -1, r;
	int work(int i, int j) {
		int rk = (i == x ? (j == x ? 1 : 2) : (i == j ? 1 : (j == x ? 2 : 3)));
		return (rk <= r);
	}
	void main() {
		for (int i = 1; i <= n; i++) if ((int)g[i].size() == n - 1) x = i;
		for (int i = 1; i <= m; i++) {
			int s = e[i].s, t = e[i].t, ox = e[i].ox, oy = e[i].oy; r = e[i].r;
			vector<int> vs, vt;
			if (ox == 0) vs.push_back(s);
			else {
				vs.push_back(s);
				if (s != t) vs.push_back(t);
				if (s != t && s != x && t != x) vs.push_back(x);
			}
			if (oy == 0) vt.push_back(t);
			else {
				vt.push_back(s);
				if (s != t) vt.push_back(t);
				if (s != t && s != x && t != x) vt.push_back(x);
			}
			int ans = 0;
			for (int j : vs) for (int k : vt) {
				ans += work(j, k);
			}
			printf("%d\n", ans);
		}
	}
}

namespace Sub2 {
	int dep[100005], anc[100005][20];
	void dfs(int u, int f) {
		anc[u][0] = f, dep[u] = dep[f] + 1; for (int i = 1; i <= 17; i++) anc[u][i] = anc[anc[u][i - 1]][i - 1];
		for (int v : g[u]) if (v != f) dfs(v, u);
	}
	int lca(int x, int y) {
		if (dep[x] < dep[y]) swap(x, y);
		for (int i = 17; ~i; i--) if (dep[x] - dep[y] >= (1 << i)) x = anc[x][i];
		if (x == y) return x;
		for (int i = 17; ~i; i--) if (anc[x][i] != anc[y][i]) x = anc[x][i], y = anc[y][i];
		return anc[x][0];
	}
	void main() {
		dfs(1, 0);
		for (int i = 1; i <= m; i++) {
			if (e[i].ox == 0 && e[i].oy == 0) printf("%d\n", (e[i].s == e[i].t));
			else if (e[i].ox + e[i].oy == 1) puts("1");
			else printf("%d\n", 1 + dep[e[i].s] + dep[e[i].t] - 2 * dep[lca(e[i].s, e[i].t)]);
		}
	}
}

namespace Sub3 {
	string s[2005]; int rk[2005][2005], vis[2005];
	typedef pair<string, int> psi;
	#define fi first
	#define se second
	vector<psi> subt[2005];
	void dfs(int u, int f) {
		for (int v : g[u]) if (v != f) { dfs(v, u), vis[v] = 1; for (psi x : subt[v]) subt[u].push_back(x); }
		stable_sort(subt[u].begin(), subt[u].end()); string now;
		for (int i = (int)subt[u].size() - 1; ~i; i--) if (vis[subt[u][i].se]) now += '1', now += subt[u][i].fi, now += '0', vis[subt[u][i].se] = 0;
		subt[u].push_back(make_pair(now, u));
	}
	void main() {
		for (int i = 1; i <= n; i++) {
//			cerr << i << endl;
			for (int j = 1; j <= n; j++) s[j] = "", subt[j].clear();
			dfs(i, 0);
			for (int j = 0, lst = 0; j < n; j = lst + 1) {
				while (lst < n - 1 && subt[i][lst + 1].fi == subt[i][j].fi) lst++;
				for (int k = j; k <= lst; k++) rk[i][subt[i][k].se] = n - lst;
			}
		}
//		for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) printf("%d%c", rk[i][j], " \n"[j == n]);
		for (int i = 1; i <= m; i++) {
			printf("%d\n", (rk[e[i].s][e[i].t] <= e[i].r));
		}
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d %d", &c, &n);
	for (int i = 1, x, y; i < n; i++) scanf("%d %d", &x, &y), g[x].push_back(y), g[y].push_back(x);
	scanf("%d", &m);
	for (int i = 1; i <= m; i++) scanf("%d %d %d %d %d", &e[i].s, &e[i].t, &e[i].ox, &e[i].oy, &e[i].r);
	if (c == 1) return Sub1::main(), 0;
	if (c == 2) return Sub2::main(), 0;
	if (c == 5 || c == 6) return Sub3::main(), 0;
}

// Farewell... max. 288+(212+130) min. 288+(202-?+128) =?
// this round too hard for me:(
