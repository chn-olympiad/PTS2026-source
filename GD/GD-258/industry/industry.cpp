#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

int main() {
	std::freopen("industry.in", "r", stdin);
	std::freopen("industry.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int c;
	std::cin >> c;

	if (c == 1) {
		int n;
		std::cin >> n;

		std::vector<int> c(n);
		for (int i = 0; i < n - 1; i++) {
			int u, v;
			std::cin >> u >> v;
			++c[--u], ++c[--v];
		}

		int rt = -1;
		for (int i = 0; i < n; i++) {
			if (c[i] == n - 1) {
				rt = i;
			}
		}

		int m;
		std::cin >> m;

		auto getrk = [&](int u, int v) -> int {
			if (u == rt) { return v == rt ? 1 : 2; }
			return v == u ? 1 : (v == rt ? 2 : 3);
		};
		auto getpath = [&](int u, int v) -> std::vector<int> {
			if (u == v) { return {u}; }
			if (v == rt) { std::swap(u, v); }
			if (u == rt) { return {rt, v}; }
			return {u, rt, v};
		};

		for (int i = 0; i < m; i++) {
			int s, t, ox, oy, r;
			std::cin >> s >> t >> ox >> oy >> r;
			--s, --t;

			auto X = getpath(s, ox ? t : s);
			auto Y = getpath(t, oy ? s : t);
			int cnt = 0;
			for (auto x : X) {
				for (auto y : Y) {
					cnt += getrk(x, y) <= r;
				}
			}
			std::cout << cnt << "\n";
		}

		return 0;
	}

	if (c == 2) {
		int n;
		std::cin >> n;

		std::vector<std::vector<int>> adj(n);
		for (int i = 0; i < n - 1; i++) {
			int u, v;
			std::cin >> u >> v;
			--u, --v;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}

		int lg = std::__lg(n);

		std::vector<std::vector<int>> stjump(lg + 1, std::vector<int> (n, -1));
		std::vector<int> dep(n);
		auto dfs = [&](auto&& self, int u) -> void {
			for (auto v : adj[u]) {
				if (v != stjump[0][u]) {
					stjump[0][v] = u;
					dep[v] = dep[u] + 1;
					self(self, v);
				}
			}
		};
		dfs(dfs, 0);
		for (int i = 1; i <= lg; i++) {
			for (int j = 0; j < n; j++) {
				if (stjump[i - 1][j] != -1) {
					stjump[i][j] = stjump[i - 1][stjump[i - 1][j]];
				} else {
					stjump[i][j] = stjump[i - 1][j];
				}
			}
		}
		auto getlca = [&](int u, int v) -> int {
			if (dep[u] > dep[v]) {
				std::swap(u, v);
			}

			int c = dep[v] - dep[u];
			for (int x = 0; c; c >>= 1, ++x) {
				if (c & 1) {
					v = stjump[x][v];
				}
			}
			if (u == v) {
				return u;
			}

			for (int i = lg; i >= 0; i--) {
				if (stjump[i][u] != stjump[i][v]) {
					u = stjump[i][u], v = stjump[i][v];
				}
			}
			return stjump[0][u];
		};

		int m;
		std::cin >> m;

		for (int i = 0; i < m; i++) {
			int s, t, ox, oy, r;
			std::cin >> s >> t >> ox >> oy >> r;
			--s, --t;

			if (ox && oy) {
				std::cout << dep[s] + dep[t] - 2 * dep[getlca(s, t)] + 1 << "\n";
			} else if (ox || oy) {
				std::cout << "1\n";
			} else {
				std::cout << "0\n";
			}
		}
	}

	return 0;
}
