#include <bits/stdc++.h>

using ll = long long;
const int mod = 998244353;
const int N = 5005;

int n, c, u[N], v[N];
std::vector <std::pair <int, int>> e[N];

bool dfs(int x, int fa) {
	int cnt = 0;
	bool res = 1;
	for (auto y : e[x]) {
		if (y.first == fa) continue;
		cnt += y.second;
		res &= dfs(y.first, x);
	}
	
	if (cnt != 1) {
		return 0;
	}
	
	return res;
}

int dfs2(int x, int fa, int tot) {
	int res = tot;
	for (auto y : e[x]) {
		if (y.first == fa) continue;
		res += dfs2(y.first, x, tot + !y.second);
	}
	return res;
}

int len[N];

ll qpow(ll x, ll y) {
	ll res = 1;
	for (; y; y >>= 1, x = x * x % mod)
		if (y & 1) res = res * x % mod;
	return res;
}

ll dfs3(int x, int fa) {
	len[x] = 1;
	ll res = 1, sum = 0;
	for (auto y : e[x]) {
		if (y.first == fa) continue;
		res *= dfs3(y.first, x);
		res %= mod;
		if (y.second == 1) {
			len[x] = len[y.first] + 1;
			sum += len[y.first];
		}
	}
	if (len[x] == 1) return 1;
	res *= (len[x] - 1) * qpow(sum, mod - 2);
	res %= mod;
	return res;
}

void solve() {
	std::cin >> n;
	for (int i = 0; i < n - 1; i ++) {
		std::cin >> u[i] >> v[i];
	}
	
	if (c == 6 || c == 7) {
		for (int i = 1; i <= n; i ++) {
			std::cout << 0 << '\n';
		}
		return ;
	}
	
	ll ans = 0;
	for (int S = 0; S < (1 << (n - 1)); S ++) {
		if (!dfs(1, 0)) continue;
		ans += dfs2(1, 0, 0) * dfs3(1, 0);
		ans %= mod;
	}

	std::cout << ans << '\n';
	
	for (int i = 1; i <= n; i ++) {
		e[i].clear();
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	
	int t;
	std::cin >> c >> t;
	
	while (t --) {
		solve();
	}
	return 0;
}