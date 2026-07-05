// Win@2026SX_Day1#AK!

#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

constexpr u32 Mod = 998244353U;

constexpr u32 add(u32 x, u32 y) {
	return (x + y >= Mod) ? (x + y - Mod) : (x + y);
}
constexpr u32 sub(u32 x, u32 y) {
	return (x - y >= Mod) ? (x - y + Mod) : (x - y);
}
constexpr u32 mul(u32 x, u32 y) {
	return 1ULL * x * y % Mod;
}
u32& cadd(u32& x, u32 y) {
	return x = add(x, y);
}
u32& csub(u32& x, u32 y) {
	return x = sub(x, y);
}
u32& cmul(u32& x, u32 y) {
	return x = mul(x, y);
}
u32 qpow(u32 a, i64 b) {
	u32 ans = 1;
	for (; b; b >>= 1, cmul(a, a)) {
		if (b & 1) {
			cmul(ans, a);
		}
	}
	return ans;
}

void solve() {
	int n;
	std::cin >> n;
	
	std::vector<std::vector<int>> adj(n);
	for (int i = 0; i < n - 1; i ++) {
		int u, v;
		std::cin >> u >> v;
		-- u;
		-- v;
		
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	std::vector<std::vector<u32>> g(n);
	std::vector<int> siz(n);
	u32 ans = 0;
	auto dfs = [&](auto&& self, int u) -> void {
		siz[u] = 1;
		if (adj[u].empty()) {
			g[u] = {0, 1};
			return;
		}
		for (auto v : adj[u]) {
			adj[v].erase(std::find(adj[v].begin(), adj[v].end(), u));
			self(self, v);
			siz[u] += siz[v];
		}
		
		std::vector<std::vector<u32>> pre(adj[u].size() + 1);
		std::vector<std::vector<u32>> suf(adj[u].size() + 1);
		pre[0] = {1};
		for (int i = 0; i < (int)adj[u].size(); i ++) {
			const int v = adj[u][i];
			pre[i + 1].resize(pre[i].size() + g[v].size() - 1);
			for (int j = 0; j < (int)pre[i].size(); j ++) {
				for (int k = 0; k < (int)g[v].size(); k ++) {
					cadd(pre[i + 1][j + k], mul(pre[i][j], g[v][k]));
				}
			}
		}
		suf[adj[u].size()] = {1};
		for (int i = adj[u].size(); i > 0; i --) {
			const int v = adj[u][i - 1];
			suf[i - 1].resize(suf[i].size() + g[v].size() - 1);
			for (int j = 0; j < (int)suf[i].size(); j ++) {
				for (int k = 0; k < (int)g[v].size(); k ++) {
					cadd(suf[i - 1][j + k], mul(suf[i][j], g[v][k]));
				}
			}
		}
		
		for (int i = 0; i < (int)adj[u].size(); i ++) {
			const int v = adj[u][i];
			if (g[u].size() <= g[v].size()) {
				g[u].resize(g[v].size() + 1);
			}
			for (int j = 0; j < (int)g[v].size(); j ++) {
				for (int x = 0; x < (int)pre[i].size(); x ++) {
					for (int y = 0; y < (int)suf[i + 1].size(); y ++) {
						const u32 P = mul(j, mul(mul(g[v][j], pre[i][x]), mul(suf[i + 1][y], qpow(j + x + y, Mod - 2))));
						cadd(g[u][j + 1], P);
						cadd(ans, mul(siz[u] - 1 - siz[v], P));
					}
				}
			}
		}
	};
	dfs(dfs, 0);
	
	std::cout << ans << '\n';
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);
	
	int c, t;
	std::cin >> c >> t;
	
	while (t --) {
		solve();
	}
	
	return 0;
}
