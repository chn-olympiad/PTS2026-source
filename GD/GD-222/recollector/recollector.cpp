#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5023, mod = 998244353;
vector<int> edge[N];
int ans[N], hvy[N];
map<int, int> dp[N];
int n;
inline int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1)
			(res *= a) %= mod;
		(a *= a) %= mod;
		b >>= 1;
	}
	return res;
}

inline int inv(int x) {
	return qpow(x, mod - 2);
}
vector<pair<int, int>> now;
inline void update(int u, int f, int x, int sum, int mul) {
	if (x >= edge[u].size()) {
		int tmp = inv(sum);
		for (const pair<int, int>& i : now) {
			(dp[u][i.second + 1] += mul * tmp % mod * i.second % mod) %= mod;
			(hvy[i.first] += mul * tmp % mod * i.second % mod) %= mod;
		}
		return;
	}
	if (edge[u][x] == f) {
		update(u, f, x + 1, sum, mul);
		return;
	}
	for (const pair<int, int>& i : dp[edge[u][x]]) {
		now.emplace_back(edge[u][x], i.first);
		update(u, f, x + 1, sum + i.first, mul * i.second % mod);
		now.pop_back();
	}
}

inline void dfs(int u, int f) {
	for (int v : edge[u]) {
		if (v == f)
			continue;
		dfs(v, u);
	}
	now.clear();
	update(u, f, 0, 0, 1);
	if (dp[u].empty())
		dp[u][1] = 1;
}

inline void dfs2(int u, int f) {
	for (int v : edge[u]) {
		if (v == f)
			continue;
		ans[v] = (ans[u] + 1 - hvy[v] + mod) % mod;
		dfs2(v, u);
	}
}

// inline int d(int a, int b) {
// 	return a * inv(b) % mod;
// }

inline void sol() {
	cin >> n;
	for (int i = 1; i <= n; i++)
		edge[i].clear();
	for (int i = 1; i <= n; i++)
		dp[i].clear();
	memset(hvy, 0, sizeof hvy);
	memset(ans, 0, sizeof ans);
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		edge[u].emplace_back(v);
		edge[v].emplace_back(u);
	}
	dfs(1, 0);
	dfs2(1, 0);
	int res = 0;
	for (int i = 2; i <= n; i++)
		(res += ans[i]) %= mod;
	// for (int i = 1; i <= n; i++)
	// 	cout << hvy[i] << " \n"[i == n];
	// cout << "0 " << d(11, 20) << ' ' << d(9, 20) << ' ' << d(1, 4) << ' ' << d(1, 2) << ' ' << d(1, 4) << " 1 1\n";
	// for (int i = 1; i <= n; i++)
	// 	cout << ans[i] << " \n"[i == n];
	cout << res << '\n';
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c, T;
	cin >> c >> T;
	while (T--)
		sol();
}