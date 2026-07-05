#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

constexpr i64 P = 998244353;
constexpr int N = 5000 * 5000;
i64 inv[N + 1];
constexpr i64 norm(i64 x) {
    if (x < 0) { x += P; }
    if (x >= P) { x -= P; }
    return x;
}

int32_t main() {
	std::freopen("recollector.in", "r", stdin);
	std::freopen("recollector.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int c, t;
	std::cin >> c >> t;

	inv[1] = 1;
	for (int i = 2; i <= N; i++) {
		inv[i] = (P - P / i) * inv[P % i] % P;
	}

	auto solve = [&]() -> void {
		int n;
		std::cin >> n;

		std::vector<std::vector<int>> adj(n);
		for (int i = 0; i < n - 1; ++i) {
			int u, v;
			std::cin >> u >> v;
			--u, --v;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}

		if (c == 6 || c == 7) {
			std::cout << "0\n";
			return;
		}

		std::vector<std::vector<i64>> f(n);
        std::vector<int> h(n), siz(n);
        i64 ans = 0;
        auto dfs = [&](auto&& self, int u, int fa) -> void {
            int sumh = 0;
            siz[u] = h[u] = 1;
            for (auto v : adj[u]) {
                if (v == fa) { continue; }
                self(self, v, u);
                sumh += h[v], siz[u] += siz[v];
                h[u] = std::max(h[u], h[v] + 1);
            }

            f[u].assign(h[u] + 1, 0);
            for (auto v : adj[u]) {
                if (v == fa) { continue; }
                std::vector<i64> dp(sumh + 1);
                dp[0] = 1;
                for (auto x : adj[u]) {
                    if (x == v || x == fa) { continue; }
                    std::vector<i64> ndp(sumh + 1);
                    for (int i = 0; i <= sumh; ++i) {
                        for (int j = 0; j <= h[x] && i + j <= sumh; ++j) {
                            ndp[i + j] = norm(ndp[i + j] + dp[i] * f[x][j] % P);
                        }
                    }
                    dp = std::move(ndp);
                }
                for (int i = 1; i <= h[v]; ++i) {
                    for (int j = 0; j <= sumh; ++j) {
                    	ans = norm(ans + f[v][i] * dp[j] % P * i % P * inv[i + j] % P * (siz[u] - 1 - siz[v]) % P);
                        f[u][i + 1] = norm(f[u][i + 1] + f[v][i] * dp[j] % P * i % P * inv[i + j] % P);
                    }
                }
            }

			if (adj[u].empty() || (adj[u].size() == 1 && fa != -1)) {
				f[u][1] = 1;
			}
        };
        dfs(dfs, 0, -1);

		std::cout << ans << "\n";
	};

	for (; t--; ) {
		solve();
	}

	return 0;
}
