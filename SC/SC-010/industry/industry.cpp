#include <bits/stdc++.h>
using namespace std;
struct IO {
	IO() {
		freopen("industry.in", "r", stdin);
		freopen("industry.out", "w", stdout);
	}
	~IO() {
		fclose(stdin);
		fclose(stdout);
	}
};
IO io;
#define pb emplace_back
const int N = 1e5 + 10;
int Tid, T;
int n, m;
vector<int> e[N];
int deg[N];
struct Que {
	int s, t, ox, oy, r, id;
} q[N];
namespace BFA {
	int rt;
	int Qry(int x, int y, int r) {
		if (x == y) return 1;
		if (x == rt) {
			if (y == rt) return 1;
			return r >= 2;
		}
		if (y == rt) return r >= 2;
		return r >= 3;
	}
	void Main(int _rt) {
		// cerr << "?? BFA\n";
		rt = _rt;
		for (int _ = 1; _ <= m; _++) {
			int s = q[_].s, t = q[_].t, ox = q[_].ox, oy = q[_].oy, r = q[_].r;
			vector<int> path({ s, t });
			if (s != rt && t != rt && s != t) path.pb(rt);
			sort(path.begin(), path.end());
			path.erase(unique(path.begin(), path.end()), path.end());
			vector<int> p1 = path, p2 = path;
			if (!ox) p1 = vector<int>{ s };
			if (!oy) p2 = vector<int>{ t };
			int ans = 0;
			for (int i : p1) for (int j : p2) ans += Qry(i, j, r);
			printf("%d\n", ans);
		}
	}
}
int dfC, dfn[N], mi[20][N], d[N];
void DFSInit(int u, int ff) {
	mi[0][dfn[u] = ++dfC] = ff, d[u] = d[ff] + 1;
	for (int v : e[u]) if (v != ff)
		DFSInit(v, u);
}
int get(int x, int y) { return dfn[x] < dfn[y] ? x : y; }
int LCA(int x, int y) {
	if (x == y) return x;
	if ((x = dfn[x]) > (y = dfn[y])) swap(x, y);
	int d = __lg(y - x++);
	return get(mi[d][x], mi[d][y - (1 << d) + 1]);
}
int Dist(int x, int y) { return d[x] + d[y] - 2 * d[LCA(x, y)]; }
namespace BFR1 {
	void Main() {
		// cerr << "?? BFR1\n";
		for (int _ = 1; _ <= m; _++) {
			int s = q[_].s, t = q[_].t, ox = q[_].ox, oy = q[_].oy;
			if (oy) swap(ox, oy), swap(s, t);
			if (!ox) printf("%d\n", s == t);
			else if (!oy) puts("1");
			else printf("%d\n", Dist(s, t) + 1);
		}
	}
}
namespace BF0 {
	int h[N], val[N], fa[N];
	void DFS(int u, int ff) {
		h[u] = 1, fa[u] = ff;
		for (int v : e[u])
			if (v != ff)
				DFS(v, u), h[u] = max(h[u], h[v] + 1);
	}
	vector<int> vec[N];
	int tC;
	vector<int> tmp[N];
	bool cmp(const vector<int> &a, const vector<int> &b) {
		int l1 = a.size(), l2 = b.size();
		for (int i = 0; i < min(l1, l2); i++) if (a[i] != b[i]) return a[i] < b[i];
		return l1 < l2;
	}
	void Main() {
		// cerr << "?? BF0\n";
		for (int _ = 1; _ <= m; _++) {
			int s = q[_].s, t = q[_].t, r = q[_].r;
			DFS(s, 0);
			for (int i = 1; i <= n; i++) vec[i].clear();
			for (int i = 1; i <= n; i++) vec[h[i]].pb(i);
			int tot = 1;
			for (int i : vec[1]) val[i] = 1;
			// int mxd = 0;
			for (int d = 2; vec[d].size(); d++) {
				tC = 0;
				for (int u : vec[d]) {
					tC++;
					tmp[tC].clear();
					for (int v : e[u]) if (v != fa[u])
						tmp[tC].pb(val[v]);
					sort(tmp[tC].begin(), tmp[tC].end(), greater<int>());
				}
				sort(tmp + 1, tmp + tC + 1, cmp);
				tC = unique(tmp + 1, tmp + tC + 1) - tmp - 1;
				for (int u : vec[d]) {
					vector<int> temp;
					for (int v : e[u]) if (v != fa[u])
						temp.pb(val[v]);
					sort(temp.begin(), temp.end(), greater<int>());
					val[u] = tot + (lower_bound(tmp + 1, tmp + tC + 1, temp, cmp) - tmp);
				}
				tot += tC;
			}
			int f = 1;
			for (int i = 1; i <= n; i++) if (val[i] > val[t]) f++;
			printf("%d\n", (f <= r));
		}
	}
}
void Solve() {
	for (int i = 1; i <= n; i++) e[i].clear(), deg[i] = 0;
	scanf("%d", &n);
	for (int i = 1, u, v; i < n; i++) scanf("%d%d", &u, &v), e[u].pb(v), e[v].pb(u), deg[u]++, deg[v]++;
	scanf("%d", &m);
	int markr1 = 1, markoxy = 1;
	for (int i = 1; i <= m; i++)
		scanf("%d%d%d%d%d", &q[i].s, &q[i].t, &q[i].ox, &q[i].oy, &q[i].r), q[i].id = i, markr1 &= q[i].r == 1, markoxy &= q[i].ox == 0 && q[i].oy == 0;
	DFSInit(1, 0);
	for (int i = 1; i <= __lg(n); i++)
		for (int j = 1; j + (1 << i) - 1 <= n; j++)
			mi[i][j] = get(mi[i - 1][j], mi[i - 1][j + (1 << (i - 1))]);
	int mark = -1;
	for (int i = 1; i <= n; i++) if (deg[i] == n - 1) mark = i;
	if (markoxy) return BF0::Main();
	if (~mark) return BFA::Main(mark);
	if (markr1) return BFR1::Main();
}
int main() {
	scanf("%d", &Tid); T = 1;
	while (T--) Solve();
	return 0;
}
// 1 4 8 9 11 12