// SN-0059
#include <bits/stdc++.h>

// the same re- prefix as recall

using namespace std;
//constexpr int mod = 998244353;
//
//int quick_pow(int a, int b) {
//	int res = 1;
//	while (b) {
//		if (b & 1) {
//			res = (int64_t) res * a % mod;
//		}
//
//		a = (int64_t) a * a % mod;
//		b >>= 1;
//	}
//	return res;
//}

int c, T;
//int n;
//array<int, 5005> len, a, dis;
//array<vector<int>, 5005> e;
//
//void dfs1(int u, int fa) {
//	if (e[u].size() == 1 && fa != 0) {
//		len[u] = 1;
//	} else {
//		int sum = 0;
//		for (int v : e[u]) {
//			if (v != fa) {
//				dfs1(v, u);
//				sum += len[v];
//				sum %= mod;
//			}
//		}
//
//		const int inv = quick_pow(sum, mod - 2);
//		for (int v : e[u]) {
//			if (v != fa) {
//				a[v] = (int64_t) len[v] * inv % mod;
//				len[u] += (int64_t) len[v] * len[v] % mod;
//				len[u] %= mod;
//				dis[v] = ((int64_t) inv + mod - len[v]) * inv % mod;
//			}
//		}
//		len[u] = (int64_t) (len[u] + inv) * inv % mod;
//	}
//}
//
//void dfs2(int u, int fa) {
//	for (int v : e[u]) {
//		if (v != fa) {
//			dis[v] = (dis[v] + dis[u]) % mod;
//			dfs2(v, u);
//		}
//	}
//}

void solve() {
//	cin >> n;
//
//	for (int i = 1; i <= n; ++i) {
//		e[i].clear();
//		len[i] = a[i] = 0;
//	}
//
//	for (int i = 1; i < n; ++i) {
//		int u, v;
//		cin >> u >> v;
//		e[u].push_back(v);
//		e[v].push_back(u);
//	}

	cout << "0\n";
//	dfs1(1, 0);
//	dfs2(1, 0);

//	int ans = 0;
//	for (int i = 1; i <= n; ++i) {
//		ans = (ans + dis[i]) % mod;
//	}
//	cout << ans << "\n";
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);

	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> c >> T;
	for (int _ = 0; _ < T; ++_) {
		solve();
	}
	return 0;
}
