#include <bits/stdc++.h>
#define eb emplace_back
#define rep(i, l, r) for (int i = l; i <= (r); ++i)
#define req(i, l, r) for (int i = l; i < (r); ++i)
#define per(i, r, l) for (int i = r; i >= (l); --i)
#define qer(i, r, l) for (int i = r; i > (l); --i)
#define int long long
using namespace std;
using pii = pair<int, int>;
using ll = long long;
const int N = 5002, mod = 998244353;
int qpow(int base, int e) {
	int res = 1;
	while (e) {
		if (e & 1) res = (ll)res * base % mod;
		base = (ll)base * base % mod, e >>= 1;
	}
	return res;
}
inline void add(int &x, const int y) {
	x += y;
	if (x >= mod) x -= mod;
}
// inline void add(ll &x, const int y) {
// 	x += y;
// 	if (x >= mod) x -= mod;
// }
int c, T, n, fa[N], dep[N], q[N], p[N], dp[N][N], l[N];
vector<int> g[N];
pii a[N];
void init(int u) {
	for (int v : g[u]) if (v != fa[u])
		dep[v] = dep[u] + 1, fa[v] = u, init(v);
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	// cout << "2/3:" << 2ll * qpow(3, mod - 2) % mod << '\n';
	// cout << "1/3:" << qpow(3, mod - 2) << '\n'; 
	// cout << "1/6:" << qpow(6, mod - 2) << '\n';
	// cout << "5/6:" << 5ll * qpow(6, mod - 2) % mod << '\n';
	// cout << "1/4:" << qpow(4, mod - 2) << '\n';
	// cout << "1/2:" << qpow(2, mod - 2) << '\n';
	// cout << "4/9:" << 4ll * qpow(9, mod - 2) % mod << '\n';
	cin >> c >> T;
	while (T--) {
		cin >> n;
		memset(l, 0, sizeof l);
		memset(fa, 0, sizeof l);
		// memset(p + 1, 0, n << 2);
		// memset(dep + 1, 0, n << 2);
		memset(dp, 0, sizeof dp);
		rep(i, 1, n) g[i].clear(); 
		req(i, 1, n) {
			int u, v;
			cin >> u >> v;
			g[u].eb(v), g[v].eb(u);
		}
		init(1);
		rep(i, 1, n) a[i] = {dep[i], i};
		sort(a + 1, a + n + 1, greater<pii>());
		int front = 1, back = 0;
		rep(i, 1, n)
			if (g[a[i].second].size() != 1)
				q[++back] = a[i].second;
			else dp[a[i].second][1] = 1, l[a[i].second] = 1;
		while (front <= back) {
			int u = q[front++], ps = 0;
			for (int v : g[u])
				if (v != fa[u]) add(ps, l[v]);
			int pi = qpow(ps, mod - 2);
			for (int v : g[u])
				if (v != fa[u]) p[v] = (ll)l[v] * pi % mod;
			for (int v : g[u]) if (v != fa[u])
				req(i, 1, n) if (dp[v][i])
					add(dp[u][i + 1], (ll)p[v] * dp[v][i] % mod);
			rep(i, 1, n) if (dp[u][i])
				add(l[u], (ll)dp[u][i] * i % mod);
		}
		// rep(i, 1, n) cout << l[i] << ' '; cout << '\n';
		// rep(i, 1, n) cout << p[i] << ' '; cout << '\n';
		// rep(i, 1, n) {
		// 	rep(j, 1, n) cout << dp[i][j] << ' ';
		// 	cout << '\n';
		// }
		int ans = 0;
		rep(i, 2, n) {
			int cnt = p[i], u = i;
			// cout << i << ':';
			while (fa[u] != 1) u = fa[u], add(cnt, p[u]);
			// cout << (dep[i] - cnt + mod) % mod  << '\n';
			add(ans, (dep[i] - cnt + mod) % mod);
		} 
		cout << ans << '\n';
	}
	return 0;
}
/*
dp_i,j: P(l_i == j)
g++ recollector.cpp -o recollector -std=c++14 -O2
ulimit -s 256000000
*/