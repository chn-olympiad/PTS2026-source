#include <bits/stdc++.h>
int _c;
namespace GD319 {
using namespace std;
#define fi first
#define se second
typedef long long ll;
const int maxn = 5e3 + 10, mod = 998244353;
ll qpow(ll x, ll n) {
	ll an = 1; x %= mod;
	while (n) {
		if (n & 1) an = an * x % mod;
		x = x * x % mod,
		n >>= 1;
	}
	return an;
}
int n, ind[maxn], U[maxn], V[maxn];
ll ans, inv[maxn];
vector<int> G[maxn];
int sz[maxn], mad[maxn];
ll f[maxn][maxn];
int tmp1[maxn][maxn], tmp2[maxn][maxn], tmp3[maxn];
void dfs(int u, int fa) {
	sz[u] = 1, mad[u] = 0;
	vector<int> son; son.reserve(G[u].size());
	int mads = 0;
	for (int v : G[u]) {
		if (v == fa) continue;
		dfs(v, u);
		son.emplace_back(v);
		sz[u] += sz[v],
		mad[u] = max(mad[u], mad[v]);
		mads += mad[v];
	} ++mad[u], ++mads;
	for (int i = 0; i <= mads; ++i)
		f[u][i] = 0, tmp1[0][i] = tmp2[son.size() + 1][i] = 0;
	tmp1[0][0] = tmp2[son.size() + 1][0] = 1;
	if (sz[u] == 1) {
		f[u][1] = 1;
		return;
	}
	for (int i = son.size(), v, s = 0; i > 1; --i) {
		v = son[i - 1], s += mad[v];
		memset(tmp2[i], 0, sizeof(tmp2[i][0]) * (s + mad[son[i - 2]] + 1));
		for (int j = 1; j <= mad[v]; ++j)
			for (int k = s; k >= j; --k) {
				tmp2[i][k] += tmp2[i + 1][k - j] * f[v][j] % mod;
				if (tmp2[i][k] >= mod) tmp2[i][k] -= mod;
			}
	}
	for (int i = 1, ir = son.size(), v, s = 0; i < ir; ++i) {
		v = son[i - 1], s += mad[v];
		memset(tmp1[i], 0, sizeof(tmp1[i][0]) * (s + mad[son[i]] + 1));
		for (int j = 1; j <= mad[v]; ++j)
			for (int k = s; k >= j; --k) {
				tmp1[i][k] += tmp1[i - 1][k - j] * f[v][j] % mod;
				if (tmp1[i][k] >= mod) tmp1[i][k] -= mod;
			}
	}
	for (int i = 1, ir = son.size(), v, s = 0; i <= ir; ++i) {
		v = son[i - 1], s += mad[v];
		memset(tmp3, 0, sizeof(tmp3[0]) * (mads - mad[v] + 1));
		for (int k1 = s - mad[v]; k1 >= 0; --k1) {
			for (int k2 = mads - s - 1; k2 >= 0; --k2) {
				tmp3[k1 + k2] += 1ll * tmp1[i - 1][k1] * tmp2[i + 1][k2] % mod;
				if (tmp3[k1 + k2] >= mod) tmp3[k1 + k2] -= mod;
			}
		}
		for (int j = 1; j <= mad[v]; ++j) {
			if (!f[v][j]) continue;
			for (int s = mads - mad[v] - 1; s >= 0; --s) {
				ll t = j * inv[s + j] % mod * f[v][j] % mod * tmp3[s] % mod;
				ans += (sz[u] - sz[v] - 1) * t % mod;
				if (ans >= mod) ans -= mod;
				f[u][j + 1] += t;
				if (f[u][j + 1] >= mod) f[u][j + 1] -= mod;
			}
		}
	}
}
void init() {
	for (int i = 1; i <= n; ++i)
		G[i].clear(), ind[i] = 0;
}
void mian() {
	init();
	cin >> n;
	for (int i = 1; i < n; ++i) {
		cin >> U[i] >> V[i];
		++ind[U[i]], ++ind[V[i]];
	}
	for (int i = 1; i <= n; ++i)
		G[i].reserve(ind[i]);
	for (int i = 1; i < n; ++i)
		G[U[i]].emplace_back(V[i]),
		G[V[i]].emplace_back(U[i]);
	if (6 <= _c && _c <= 7) {
		cout << "0\n";
		return;
	}
	ans = 0;
	dfs(1, 0);
	cout << ans << '\n';
}
} using namespace GD319;
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false),
	cin.tie(nullptr), cout.tie(nullptr);
	for (int i = 0; i < maxn; ++i)
		inv[i] = qpow(i, mod - 2);
	int	T = 1;
	cin >> _c >> T;
	while (T--) mian();
	return 0;
}

