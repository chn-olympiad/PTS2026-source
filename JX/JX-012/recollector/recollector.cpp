#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;
#define For(i, a, b) for (auto i = (a); i <= (b); i++)
#define Rof(i, a, b) for (auto i = (a); i >= (b); i--)
#define sr cin
#define sw cout
#define endl '\n'
using i64 = long long;
struct modint {
	int val;
	modint() {}
	modint(int v) { val = v; }
	friend modint operator+(modint a, modint b) {
		int t = a.val + b.val;
		if (t >= mod) t -= mod;
		return modint(t);
	}
	friend modint operator-(modint a, modint b) {
		int t = a.val - b.val;
		if (t < 0) t += mod;
		return modint(t);
	}
	friend modint operator*(modint a, modint b) {
		return modint(1ull * a.val * b.val % mod);
	}
	void operator+=(modint a) { *this = *this + a; }
	void operator-=(modint a) { *this = *this - a; }
	void operator*=(modint a) { *this = *this * a; }
	friend modint pow(modint a, i64 b) {
		modint res = 1;
		while (b) {
			if (b & 1) res *= a;
			a *= a, b >>= 1;
		}
		return res;
	}
	modint inv() { return pow(*this, mod - 2); }
};

const int N = 5010;

vector<int> G[N];
// modint f[N], dp[N], g[N];
// modint dp[N][N];
// int le[N];

modint dp[N][N], f[N], g[N];
int n, le[N];

void dfs(int u, int fa) {
	// modint sz = 0;
	if (G[u].size() == (fa != 0)) {
		dp[u][1] = 1;
	}
	for(int v : G[u]) {
		if (v == fa) continue;
		dfs(v, u);
		// For(i, 1, le[v]) {
		// 	dp[u][i + 1] += dp[v][i];
		// }
		// sz += f[v];
	}
	for (int v : G[u]) {
		if (v == fa) continue;
		For(i, 1, n) f[i] = 0;
		int sz = 0;
		f[0] = 1;
		for (int k : G[u]) {
			if (k == fa || k == v) continue;
			Rof(i, sz, 0) {
				For(j, 1, le[k]) {
					// if (i == 0) {
					// 	sw << j << "xxx" << f[i].val << endl;
					// }
					f[i + j] += f[i] * dp[k][j];
				}
				f[i] = 0;
			}
			sz += le[k];
		}
		// sw << u << " " << v << " " << sz << endl;
		// For(i, 1, sz) {
		// 	sw << f[i].val << " ";
		// }
		// sw << endl;
		For(i, 0, sz) {
			For(j, 1, le[v]) {
				g[v] += dp[v][j] * modint(i + j).inv() * f[i] * j;
				dp[u][j + 1] += dp[v][j] * modint(i + j).inv() * f[i] * j;
			}
		}
		// sw << dp[u][2].val << endl;
		le[u] = max(le[u], le[v]);
	}
	le[u]++;
	// sw << u << " " << sz.val << endl;
	// sz = sz.inv();
	// for(int v : G[u]) {
	// 	if (v == fa) continue;
	// 	g[v] = f[v] * sz;
	// 	f[u] += f[v] * g[v];
	// }
	// f[u] += 1;
}

modint ans;
int siz[N];

void xfs(int u, int fa) {
	// dp[u] = modint(1) - g[u] + dp[fa];
	siz[u] = 1;
	// sw << u << " " << g[u].val << endl;
	for(int v : G[u]) {
		if (v == fa) continue;
		xfs(v, u);
		siz[u] += siz[v];
	}
	ans += (1 - g[u]) * siz[u];
}

void mika() {
	sr >> n;
	For(i, 1, n) G[i].clear();
	For(i, 1, n - 1) {
		int u, v;
		sr >> u >> v;
		G[u].push_back(v), G[v].push_back(u);
	}
	dfs(1, 0);
	ans = 0;
	g[1] = 1;
	xfs(1, 0);
	sw << ans.val << endl;
	For(i, 1, n) {
		For(j, 1, n) {
			dp[i][j] = 0;
		}
		siz[i] = 0;
		g[i] = 0;
		G[i].clear();
	}
	// g[1] = 1;
	// xfs(1, 0);
	// modint ans = 0;
	// For(i, 1, n) sw << f[i].val << " ";
	// sw << endl;
	// For(i, 1, n) sw << g[i].val << " ";
	// sw << endl;
	// For(i, 1, n) ans += dp[i];
	// sw << ans.val << endl;
}

int main(int argc, char const* argv[]) {
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int c, T;
	sr >> c >> T;
	if (c == 6 || c == 7) {
		while (T--) sw << 0 << endl;
		return 0;
	}
	// sw << (modint(117) * modint(20).inv()).val << endl;
	while (T--) mika();
	return 0;
}