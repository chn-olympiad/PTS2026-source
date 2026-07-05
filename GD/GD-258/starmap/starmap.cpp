#include "starmap.h"
#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

int cid;

void init(int c, int t) {
	cid = c;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	std::vector<std::vector<int>> rk(n, std::vector<int> (n, -1));
	int t = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < i; j++) {
			rk[i][j] = rk[j][i] = t++;
		}
	}

	int mask = 0;
	for (int i = 0; i < m; i++) {
		--u[i], --v[i], mask |= 1 << rk[u[i]][v[i]];
	}

	std::vector<std::vector<int>> prv(1 << t, std::vector<int> (k, -1));
	std::vector<int> f(1 << t, p + 1);
	std::queue<int> que;
	f[mask] = 0, que.push(mask);
	for (; !que.empty(); ) {
		auto u = que.front();
		que.pop();

		std::vector<int> p(k);
		auto dfs = [&](auto&& self, int x, int last) -> void {
			if (x == k) {
				int s = 0;
				for (int i = 0; i < k; i++) {
					for (int j = i + 1; j < k; j++) {
						s |= 1 << rk[p[i]][p[j]];
					}
				}
				if (f[u ^ s] > f[u] + 1) {
					prv[u ^ s] = p, f[u ^ s] = f[u] + 1;
					que.push(u ^ s);
				}

				return;
			}
			for (int j = last + 1; j < n; j++) {
				p[x] = j, self(self, x + 1, p[x]);
			}
		};
		dfs(dfs, 0, -1);
	}

	int state = mask;
	for (int i = 0; i < 1 << t; i++) {
		if (f[i] <= p && __builtin_popcount(state) < __builtin_popcount(i)) {
			state = i;
		}
	}

	auto trans = [&](std::vector<int> vec) -> std::vector<int> {
		for (auto& x : vec) { ++x; }
		return vec;
	};

	report(__builtin_popcount(state));
	for (; state != mask; ) {
		invert(trans(prv[state]));

		int s = 0;
		for (int i = 0; i < k; i++) {
			for (int j = i + 1; j < k; j++) {
				s |= 1 << rk[prv[state][i]][prv[state][j]];
			}
		}
		state ^= s;
	}
}
