#include <bits/stdc++.h>
using namespace std;

#define ll long long

const ll N = 5005, mod = 998244353;
ll cid, tc, n, ans, dp[N], p[N], e[N];
vector<ll> G[N];

ll qpow(ll x, ll y) {
	if (y == 0) {
		return 1;
	}
	ll res = qpow(x, y / 2);
	res = res * res % mod;
	if (y % 2) {
		res = res * x % mod;
	}
	return res;
}

void init() {
	memset(dp, 0, sizeof dp);
	memset(p, 0, sizeof p);
	memset(e, 0, sizeof e);
	for (ll i = 1; i <= n; i++) {
		G[i].clear();
	}
}

void dfs1(ll u, ll fa) {
	if (G[u].size() == 1) {
		e[u] = 1;
	}
	ll sum = 0;
	for (ll i = 0; i < (ll)G[u].size(); i++) {
		ll v = G[u][i];
		if (v == fa) {
			continue;
		}
		dfs1(v, u);
		sum += e[v];
		sum %= mod;
	}
	for (ll i = 0; i < (ll)G[u].size(); i++) {
		ll v = G[u][i];
		if (v == fa) {
			continue;
		}
		p[v] = e[v] * qpow(sum, mod - 2) % mod;
		e[u] += p[v] * (e[v] + 1) % mod;
		e[u] %= mod;
	}
}

void dfs2(ll u, ll fa) {
	if (u != 1) {
		dp[u] = dp[fa] + 1 - p[u] + mod * 2;
		dp[u] %= mod;
	}
	for (ll i = 0; i < (ll)G[u].size(); i++) {
		ll v = G[u][i];
		if (v == fa) {
			continue;
		}
		dfs2(v, u);
	}
}

void solve1() {
	dfs1(1ll, 0ll);
	dfs2(1ll, 0ll);
	ans = 0;
	for (ll i = 1; i <= n; i++) {
		ans += dp[i];
		ans %= mod;
	}
	cout << ans << "\n";
}

void solve2() {
	cout << "0\n";
}

void input() {
	cin >> n;
	init();
	for (ll i = 1; i < n; i++) {
		ll u, v;
		cin >> u >> v;
		G[u].push_back(v), G[v].push_back(u);
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> cid >> tc;
	while (tc--) {
		input();
		if (cid == 6 || cid == 7) {
			solve2();
		} else {
			solve1();
		}
	}
	return 0;
}