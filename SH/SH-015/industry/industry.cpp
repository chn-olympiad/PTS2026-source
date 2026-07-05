#include <bits/stdc++.h>
#define FOR(i, l, r) for (int i = (l); i <= (r); ++i)
#define ROF(i, r, l) for (int i = (r); i >= (l); --i)
#define PII pair<int, int>
#define SZ(v) int((v).size())
#define allc(v) (v).begin(), (v).end()
#define popc(x) __builtin_popcount(x)
#define MP make_pair
#define PB push_back
#define FI first
#define SE second
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
bool Mbe;
int cid;
namespace lyl {
	const int N = 3e5 + 5;
	const ull P = 1e9 + 9;
	const ull c = 1145141;
	int n, sz[N], m, dep[N], rk[N], tot, de[N], f[N], g[N], se[N], fr[N], ft[N];
	vector<int> G[N], vec[N], son[N], sons[N];
	struct node {
		int u, fro;
	} e[N];
	map<PII, int> mp;
	void dfs0(int u, int fa) {
		dep[u] = 1, son[u].clear();
		for (int v: G[u]) {
			if (v == fa) continue;
			dfs0(v, u);
			son[u].PB(v);
			dep[u] = max(dep[u], dep[v] + 1);
		}
		vec[dep[u]].PB(u);
	}
	bool cmp0(int x, int y) {
		return rk[x] > rk[y];
	}
	bool cmp1(int x, int y) {
		int u1 = e[x].u, u2 = e[y].u;
		int f1 = e[x].fro, f2 = e[y].fro;
		int cnt1 = SZ(G[u1]) - (f1 > 0), cnt2 = SZ(G[u2]) - (f2 > 0);
		int len = min(cnt2, cnt1) - 1;
		int p0 = -1, p1 = -1;
		FOR (i, 0, len) {
			++p0, ++p1;
			while (e[sons[u1][p0]].u == f1) ++p0;
			while (e[sons[u2][p1]].u == f2) ++p1;
			assert(p0 < SZ(sons[u1]) && p1 < SZ(sons[u2]));
			int v1 = sons[u1][p0], v2 = sons[u2][p1];
			if (rk[v1] == rk[v2]) continue;
			return rk[v1] > rk[v2];
		}
		return cnt1 > cnt2;
	}
	bool check(int x, int y) {
		int u1 = e[x].u, u2 = e[y].u;
		int f1 = e[x].fro, f2 = e[y].fro;
		int cnt1 = SZ(G[u1]) - (f1 > 0), cnt2 = SZ(G[u2]) - (f2 > 0);
		if (cnt1 != cnt2) return 0;
		int len = min(cnt2, cnt1) - 1;
		int p0 = -1, p1 = -1;
		FOR (i, 0, len) {
			++p0, ++p1;
			while (e[sons[u1][p0]].u == f1) ++p0;
			while (e[sons[u2][p1]].u == f2) ++p1;
			int v1 = sons[u1][p0], v2 = sons[u2][p1];
			if (rk[v1] != rk[v2]) return 0;
		}
		return 1;
	}
	void dfs_0(int u, int fa) {
		ft[u] = fa;
		for (int v: G[u]) {
			if (v == fa) continue;
			dfs_0(v, u);
			if (f[v] + 1 > f[u]) {
				se[u] = f[u], f[u] = f[v] + 1, fr[u] = v;
			} else se[u] = max(se[u], f[v] + 1);
		}
	}
	void dfs_1(int u, int fa) {
		for (int v: G[u]) {
			if (v == fa) continue;
			g[v] = max(g[u] + 1, fr[u] == v ? se[u] + 1 : f[u] + 1);
			dfs_1(v, u);
		}
	}

	void dfs_2(int u, int fa) {
		ft[u] = fa;
		for (int v: G[u]) {
			if (v == fa) continue;
			dfs_2(v, u);
		}
	}
	int lst[N], nowc[N];
	vector<PII> qry[N];
	struct fenwick {
		int tr[N];
		void clear() {
			memset(tr, 0, sizeof(tr));
		}
		void upd(int x, int k) {
			while (x) {
				tr[x] += k;
				x -= x & -x;
			}
		}
		int qry(int x) {
			int res = 0;
			while (x <= tot) {
				res += tr[x];
				x += x & -x;
			}
			return res;
		}
	} fen;
	int sum[N], F[N][20], ud[N], L[N], R[N], timer;
	void dfs_3(int u, int fa) {
		F[u][0] = fa;
		FOR (i, 1, 19) F[u][i] = F[F[u][i - 1]][i - 1];
		ud[u] = ud[fa] + 1;
		L[u] = ++timer;
		for (int v: G[u]) {
			if (v == fa) continue;
			dfs_3(v, u);
		}
		R[u] = timer;
	}
	bool up(int x, int y) { return !x || (L[x] <= L[y] && R[y] <= R[x]); };
	int jump(int x, int y) {
		ROF (k, 19, 0) {
			if (!up(F[x][k], y)) x = F[x][k];
		}
		return x;
	}
	void dfs_4(int u, int fa) {
		if (fa) fen.upd(rk[mp[MP(fa, u)]], 1);
		fen.upd(rk[mp[MP(u, fa)]], -1);
		fen.upd(rk[mp[MP(u, 0)]], 1);
		for (PII t: qry[u]) {
			int p = t.FI + 1, id = t.SE;
			sum[id] -= fen.qry(p);
		}
		fen.upd(rk[mp[MP(u, 0)]], -1);
		for (int v: G[u]) {
			if (v == fa) continue;
			dfs_4(v, u);
		}
		if (fa) fen.upd(rk[mp[MP(fa, u)]], -1);
		fen.upd(rk[mp[MP(u, fa)]], 1);
	}
	int deg[N], cnt0[2], cnt1[2];
	void solveA() {
		cin >> m;
		FOR (i, 1, n) deg[i] = SZ(G[i]);
		int rt = 0;
		FOR (i, 1, n) if (deg[i] == n - 1) rt = i;
		FOR (i, 1, m) {
			int x, y, ox, oy, r;
			cin >> x >> y >> ox >> oy >> r;
			memset(cnt0, 0, sizeof(cnt0));
			memset(cnt1, 0, sizeof(cnt1));
			if (x == y) {
				cout << 1 << '\n';
				continue;
			}
			int ans = 0;
			vector<int> v1, v2;
			if (!ox) v1 = {x};
			else if (x == rt || y == rt) v1 = {y != rt ? y : x, rt};
			else v1 = {x, y, rt};
			if (!oy) v2 = {y};
			else if (x == rt || y == rt) v2 = {y != rt ? y : x, rt};
			else v2 = {x, y, rt};
			for (int a: v1) {
				for (int b: v2) {
					if (a == b) ++ans;
					else if (a == rt || b == rt) ans += r >= 2;
					else ans += r >= 3;
				}
			}
			cout << ans << '\n';
		}
	}
	int lca(int u,int v ){
		if (up(u, v)) return u;
		if (up(v, u)) return v;
		ROF (k, 19, 0) {
			if (!up(F[u][k], v)) u = F[u][k];
		}
		return F[u][0];
	}
	int dist(int x, int y) {
		return ud[x] + ud[y] - 2 * ud[lca(x, y)];
	}
	void solveB() {
		cin >> m;
		FOR (i, 1, m) {
			int x, y, ox, oy, r;
			cin >> x >> y >> ox >> oy >> r;
			if (!ox && !oy) {
				cout << (x == y) << '\n';
				continue;
			}
			if (!ox || !oy) {
				cout << 1 << '\n';
				continue;
			}
			cout << dist(x, y) + 1 << '\n';
		}
	}
	void solve() {
		cin >> n;
		FOR (i, 1, n - 1) {
			int u, v;
			cin >> u >> v;
			G[u].PB(v);
			G[v].PB(u);
		}
		if (cid == 1) {
			solveA();
			return;
		}
		dfs_3(1, 0);
		if (cid == 2) {
			solveB();
			return;
		}
		dfs_0(1, 0);
		dfs_1(1, 0);
		FOR (u, 1, n) {
			for (int v: G[u]) {
				e[++tot] = (node){u, v};
				sons[v].PB(tot);
				if (v == ft[u]) {
					vec[f[u]].PB(tot);
				} else {
					vec[max(g[u], fr[u] == v ? se[u] : f[u])].PB(tot);
				}
			}
			e[++tot] = (node){u, 0};
			vec[max(f[u], g[u])].PB(tot);
		}
		int now = 0;
		FOR (j, 0, n) {
			for (int id: vec[j]) {
				int u = e[id].u;
				if (lst[u] != nowc[u]) {
					lst[u] = nowc[u];
					sort(allc(sons[u]), cmp0);
				}
			}
			sort(allc(vec[j]), cmp1);
			now += SZ(vec[j]);
			FOR (i, 0, SZ(vec[j]) - 1) {
				int id = vec[j][i];
				++nowc[e[id].fro];
				rk[id] = now--;
				if (i > 0 && check(id, vec[j][i - 1])) rk[id] = rk[vec[j][i - 1]];
			}
			now += SZ(vec[j]);
		}
		FOR (i, 1, tot) {
			int u = e[i].u, v = e[i].fro;
			mp[MP(u, v)] = i;
		}
		
		FOR (u, 1, n) fen.upd(rk[mp[MP(u, ft[u])]], 1);
		cin >> m;
		FOR (i, 1, m) {
			int x, y, ox, oy;
			cin >> x >> y >> ox >> oy >> sum[i];
			if (x == y) continue;
			int idy = up(y, x) ? mp[MP(y, jump(x, y))] : mp[MP(y, ft[y])];
			sum[i] -= 1 + fen.qry(rk[idy] + 1);
			qry[x].PB(MP(rk[idy], i));
		}
		fen.clear();
		dfs_4(1, 0);
		FOR (i, 1, m) {
			cout << (sum[i] >= 0) << '\n';
		}
	}
}
bool Meb;
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T = 1; cin >> cid;
	while (T--) lyl::solve();
	// cerr << "Space: " << abs(&Meb - &Mbe) / 1024.0 /1024.0 << "MB\n";
	// cerr << "Time: " << clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";
	return 0;
}