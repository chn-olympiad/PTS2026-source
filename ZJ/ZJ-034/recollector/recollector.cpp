#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)r; i++)
#define R(i, r, l) for (int i = r; i >= (int)l; i--)
#define FileIO(filename) \
	freopen(filename ".in", "r", stdin); \
	freopen(filename ".out", "w", stdout)

const int N = 5003, mod = 998'244'353;

inline int jia(int x, int y) {
	return x + y >= mod ? x + y - mod : x + y;
}
inline void add(int& x, int y) {
	x = x + y >= mod ? x + y - mod : x + y;
}
inline int jian(int x, int y) {
	return x < y ? x + mod - y : x - y;
}
inline void mns(int& x, int y) {
	x = x < y ? x + mod - y : x - y;
}
int power(int x, int y = mod - 2, int res = 1) {
	for (; y; y >>= 1, x = (ll)x * x % mod) {
		if (y & 1) res = (ll)res * x % mod;
	}
	return res;
}

int inv[N];

int n, ans[N], dp[N][N], f[N][N], g[N][N];
int dfc, re[N], dfn[N], siz[N], P[N];
vi G[N];

void dfs(int u, int fa) {
	siz[u] = 1, dfn[u] = ++dfc;
	re[dfc] = u;
	if (sz(G[u]) == 1 && fa) {
		dp[u][1] = 1;
		return;
	}
	memset(f[u], 0, sizeof f[u]);
	f[u][0] = 1;
	for (auto v : G[u]) if (v != fa) {
		dfs(v, u);
		memcpy(g[u], f[u], sizeof f[u]);
		memset(f[u], 0, sizeof f[u]);
		L(i, 0, siz[u]) L(j, 0, siz[v]) {
			add(f[u][i + j], (ll)g[u][i] * dp[v][j] % mod);
		}
		siz[u] += siz[v];
	}
	for (auto v : G[u]) if (v != fa) {
		int p = 0; 
		for (; dp[v][p] == 0; p++);
		int P = 0, iv = power(dp[v][p]);
		memset(g[u], 0, sizeof g[u]);
		L(i, p, siz[u] - siz[v] + p) {
			g[u][i - p] = f[u][i];
			L(j, p + 1, min(i, siz[v])) {
				mns(g[u][i - p], (ll)g[u][i - j] * dp[v][j] % mod);
			}
			g[u][i - p] = (ll)g[u][i - p] * iv % mod;
		}
//		L(i, 1, siz[u] - siz[v] + 1) {
//			g[u][i - 1] = f[u][i];
//			L(j, 2, min(siz[v], i)) mns(g[u][i - 1], (ll)g[u][i - j] * dp[v][j] % mod);
//			g[u][i - 1] = (ll)g[u][i - 1] * iv % mod;
//		}
//		if (u == 1) cerr << v << ": " << g[u][0] << ' ' << g[u][1] << ' ' << g[u][2] << ' ' << g[u][3] << '\n';
		L(i, 0, siz[u] - siz[v]) L(j, 0, siz[v]) {
			int val = (ll)dp[v][j] * g[u][i] % mod * j % mod * inv[i + j] % mod;
			add(dp[u][j + 1], val);
			add(P, val);
		}
//		cerr << u << " -> " << v << ": " << jian(1, P) << '\n';
		add(ans[dfn[v]], jian(1, P));
		mns(ans[dfn[v] + siz[v]], jian(1, P));
	}
}

void solve() {
	cin >> n;
	L(i, 1, n) {
		vi().swap(G[i]);
	}
	L(i, 1, n - 1) {
		int u, v;
		cin >> u >> v;
		G[u].pb(v);
		G[v].pb(u);
	}
	dfc = 0;
	fill(ans, ans + n + 1, 0);
	memset(dp, 0, sizeof dp);
	dfs(1, 0);
	int Ans = 0;
	L(i, 1, n) add(ans[i], ans[i - 1]);
	L(i, 1, n) add(Ans, ans[i]);
//	L(i, 1, n) cerr << re[i] << ": " << ans[i] << '\n';
	cout << Ans << '\n';
}

int main() {
	FileIO("recollector");
	int testid, T;
	L(i, 1, N - 1) inv[i] = power(i);
	for (qio(), cin >> testid >> T; T--; solve());
	return 0;
}
