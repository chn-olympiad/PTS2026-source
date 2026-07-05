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
const int N = 5e3 + 5;
const int mod = 998244353;
inline int adds(int x, int y) { return (x + y >= mod) ? x + y - mod : x + y; }
inline void add(int &x, int y) { x = (x + y >= mod) ? x + y - mod : x + y; }
inline int decs(int x, int y) { return (x >= y) ? x - y : x + mod - y; }
inline void dec(int &x, int y) { x = (x >= y) ? x - y : x + mod - y; }
inline int muls(int x, int y) { return 1ll * x * y % mod; }
inline void mul(int &x, int  y) { x = 1ll * x * y % mod; }
inline int qpow(int x, int y) {
	int res = 1;
	while (y) {
		if (y & 1) mul(res, x);
		y >>= 1;
		mul(x, x);
	}
	return res;
}
inline int divs(int x, int y) { return 1ll * x * qpow(y, mod - 2) % mod; }
inline void div(int &x, int y) { x = 1ll * x * qpow(y, mod - 2) % mod; }
int d[N][N], inv[N];
void init(int n) {
	FOR (i, 1, n) inv[i] = qpow(i, mod - 2);
	FOR (i, 1, n) FOR (j, 1, n) d[i][j] = muls(i, inv[j]);
}
namespace lyl {
	int n, f[N][N], ans[N], sz[N], pre[N][N], suf[N][N], lst[N], h[N], nows[N];
	vector<int> G[N];
	void dfs(int u, int fa) {
		for (int v: G[u]) {
			if (v == fa) continue;
			dfs(v, u);
		}
		if (SZ(G[u]) == 1 && fa > 0) {
			sz[u] = 1;
			f[u][1] = 1;
			return;
		}
		int sum = 0;
		for (int v: G[u]) {
			if (v == fa) continue;
			sum += sz[v];
		}
		sz[u] = 0;
		int cur = u, now = 0;
		pre[u][0] = 1;
		nows[u] = 0;
		FOR (i, 1, sum) pre[u][i] = 0;
		for (int v: G[u]) {
			if (v == fa) continue;
			lst[v] = cur;
			FOR (x, 0, sum) pre[v][x] = 0;
			FOR (x, 0, now) {
				if (!pre[cur][x]) continue;
				FOR (y, 1, sz[v]) {
					add(pre[v][x + y], muls(f[v][y], pre[cur][x]));
				}
			}
			now += sz[v];
			nows[cur = v] = now;
		}
		cur = G[u].back() == fa ? G[u][SZ(G[u]) - 2] : G[u].back();
		FOR (i, 1, n) suf[cur][i] = 1;
		ROF (i, SZ(G[u]) - 1, 0) {
			int v = G[u][i];
			if (v == fa || v == cur) continue;
			FOR (x, 0, sum) suf[v][x] = 0;
			FOR (i, 1, nows[v]) {
				if (!suf[cur][i]) continue;
				FOR (j, 1, sz[cur]) {
					add(suf[v][i], muls(muls(f[cur][j], d[i][i + j]), suf[cur][i + j]));
				}
			}
			cur = v;
		}
		for (int v: G[u]) {
			if (v == fa) continue;
			int all = 1;
			FOR (x, 0, nows[lst[v]]) {
				if (!pre[lst[v]][x]) continue;
				FOR (y, 1, sz[v]) {
					if (x + y > n) continue;
					int val = muls(suf[v][x + y], muls(pre[lst[v]][x], muls(f[v][y], d[y][x + y])));
					dec(all, val), add(h[y + 1], val);
				}
			}
			ans[v] = all;
		}
		sz[u] = 0;
		for (int v: G[u]) {
			if (v == fa) continue;
			sz[u] = max(sz[u], sz[v]);
		}
		++sz[u];
		FOR (i, 1, sz[u]) f[u][i] = h[i], h[i] = 0;
	}
	void dfs2(int u, int fa) {
		add(ans[u], ans[fa]);
		for (int v: G[u]) {
			if (v == fa) continue;
			dfs2(v, u);
		}
	}
	void solve() {
		cin >> n;
		FOR (i, 1, n) G[i].clear();
		FOR (i, 1, n - 1) {
			int u, v;  cin >> u >> v;
			G[u].PB(v); G[v].PB(u);
		}
		FOR (i, 1, n) FOR (j, 1, n) f[i][j] = 0;
		FOR (i, 1, n) ans[i] = 0;
		dfs(1, 0);
		dfs2(1, 0);	
		int s = 0;
		FOR (i, 1, n) add(s, ans[i]);
		cout << s << '\n';
	}
}
bool Meb;
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	init(5000);
	int T; cin >> cid >> T;
	while (T--) lyl::solve();
	cerr << "Space: " << abs(&Meb - &Mbe) / 1024.0 /1024.0 << "MB\n";
	cerr << "Time: " << clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";
	return 0;
}