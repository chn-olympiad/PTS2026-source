//写不完了呜呜呜，只能交暴力了，太丢脸了呜呜呜 
#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#define mems(x, v) memset((x), (v), sizeof (x))
#define mcpy(x, y) memcpy((x), (y), sizeof (x))
using namespace std;
typedef pair <int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef long double wisdom;

struct item {int lvl, lab;};
bool operator < (item x, item y) {
	return x.lvl != y.lvl ? x.lvl < y.lvl : x.lab > y.lab;
}
bool operator > (item x, item y) {
	return x.lvl != y.lvl ? x.lvl > y.lvl : x.lab < y.lab;
}
bool operator == (item x, item y) {
	return x.lvl == y.lvl && x.lab == y.lab;
}

const int N = 1e5 + 5;
struct Edge {int now, nxt;} e[N << 1]; int head[N], deg[N], cur;
void add(int u, int v) {e[++cur].now = v, e[cur].nxt = head[u], head[u] = cur;}
int fat[N], jmp[19][N], dep[N];
void bf(int u, int fa) {
	dep[u] = dep[fa] + 1, fat[u] = jmp[0][u] = fa;
	for (int i = 1; i <= 18; i++) jmp[i][u] = jmp[i - 1][jmp[i - 1][u]];
	for (int i = head[u], v; i; i = e[i].nxt) if ((v = e[i].now) != fa) bf(v, u);
}
int LCA(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v); for (int i = 18; ~i; i--) if (dep[u] - dep[v] >= (1 << i)) u = jmp[i][u];
	if (u == v) return u; for (int i = 18; ~i; i--) if (jmp[i][u] != jmp[i][v]) u = jmp[i][u], v = jmp[i][v];
	return fat[u];
}
vector <int> route(int u, int v) {
	vector <int> T; if (dep[u] < dep[v]) swap(u, v);
	while (dep[u] != dep[v]) T.push_back(u), u = fat[u];
	while (u != v) T.push_back(u), T.push_back(v), u = fat[u], v = fat[v];
	T.push_back(u); return T;
}
struct QX {int u, r, id;}; vector <QX> qry[N];
int n, q, mxd[N], SS[N], lim; item rk[N]; vector <item> SN[N]; vector <int> Ve[N]; ll ans[N];
void dfs1(int u, int fa) {
	mxd[u] = 1, fat[u] = fa;
	for (int i = head[u], v; i; i = e[i].nxt) if ((v = e[i].now) != fa) dfs1(v, u), mxd[u] = max(mxd[u], mxd[v] + 1);
	lim = max(lim, mxd[u]); Ve[mxd[u]].push_back(u);
}
int main() {
	freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
	int id; scanf("%d%d", &id, &n);
	for (int i = 1, u, v; i < n; i++) scanf("%d%d", &u, &v), add(u, v), add(v, u), deg[u]++, deg[v]++;
	scanf("%d", &q); bf(1, 0);
	if (id == 1) {
		int rt = -1; for (int i = 1; i <= n; i++) if (deg[i] == n - 1) {rt = i; break;}
		while (q--) {
			int s, t, ox, oy, r, ans = 0; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			vector <int> X = (!ox ? vector<int>{s} : route(s, t)), Y = (!oy ? vector<int>{t} : route(s, t));
			for (int x : X) for (int y : Y) {
				if (x == rt) ans += ((y == rt ? 1 : 2) <= r);
				else ans += ((y == x ? 1 : y == rt ? 2 : 3) <= r);
			}
			printf("%d\n", ans);
		}
		return 0;
	}
	if (id == 2) {
		while (q--) {
			int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
			if (!ox && !oy) printf("%d\n", s == t ? 1 : 0);
			else if (ox && oy) printf("%d\n", dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1);
			else puts("1");
		}
		return 0;
	}
	for (int i = 1, s, t, ox, oy, r; i <= q; i++) {
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
		vector <int> X = (!ox ? vector<int>{s} : route(s, t)), Y = (!oy ? vector<int>{t} : route(s, t));
		for (int x : X) for (int y : Y) qry[x].push_back({y, r, i});
	}
	for (int u = 1; u <= n; u++) {
		for (int i = 1; i <= n; i++) SN[i].clear();
		for (int i = 1; i <= lim; i++) Ve[i].clear();
		lim = 0, dfs1(u, 0); SS[lim + 1] = 0;
		for (int d = 1; d <= lim; d++) {
			if (d == 1) {
				for (int x : Ve[d]) rk[x] = {1, 1};
				continue;
			}
			for (int x : Ve[d]) {
				for (int i = head[x], v; i; i = e[i].nxt) if ((v = e[i].now) != fat[x]) SN[x].push_back(rk[v]);
				sort(SN[x].begin(), SN[x].end(), [](item x, item y) {return x > y;});
			}
			sort(Ve[d].begin(), Ve[d].end(), [&](int x, int y) {return SN[x] > SN[y];});
			for (int i = 0, sz = Ve[d].size(), j; i < sz; i++) {if (!i || SN[Ve[d][i]] != SN[Ve[d][i - 1]]) j = i + 1; rk[Ve[d][i]] = {d, j};}
		}
		for (int d = lim; d; d--) SS[d] = SS[d + 1] + Ve[d].size();
		for (auto [x, r, id] : qry[u]) ans[id] += (SS[rk[x].lvl + 1] + rk[x].lab <= r);
	}
	for (int i = 1; i <= q; i++) printf("%lld\n", ans[i]);
	return 0;
}
