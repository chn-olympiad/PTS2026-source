#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

using u32 = uint32_t;
using u64 = uint64_t;
using i32 = int32_t;
using i64 = int64_t;

namespace A {
	void slv() {
		u32 n;
		std::cin >> n;
		std::vector<u32> occ(n);
		for (u32 i = 0; i < n - 1; ++i) {
			u32 u, v;
			std::cin >> u >> v;
			--u, --v;
			++occ[u], ++occ[v];
		}
		u32 R = 0;
		for (u32 i = 0; i < n; ++i) {
			if (occ[i] > occ[R]) {
				R = i;
			}
		}
		u32 q;
		std::cin >> q;
		while (q--) {
			u32 s, t, ox, oy, r;
			std::cin >> s >> t >> ox >> oy >> r;
			--s, --t;
			std::vector<u32> X, Y;
			if (ox == 0) {
				X.emplace_back(s);
			} else {
				if (s == t) {
					X.emplace_back(s);
				} else if (s == R || t == R) {
					X.emplace_back(s);
					X.emplace_back(t);
				} else {
					X.emplace_back(s);
					X.emplace_back(R);
					X.emplace_back(t);
				}
			}
			if (oy == 0) {
				Y.emplace_back(t);
			} else {
				if (s == t) {
					Y.emplace_back(s);
				} else if (s == R || t == R) {
					Y.emplace_back(s);
					Y.emplace_back(t);
				} else {
					Y.emplace_back(s);
					Y.emplace_back(R);
					Y.emplace_back(t);
				}
			}
			u32 ans = 0;
			for (u32 x : X) {
				for (u32 y : Y) {
					u32 rnk;
					if (x == y) {
						rnk = 1;
					} else if (x == R || y == R) {
						rnk = 2;
					} else {
						rnk = 3;
					}
					if (rnk <= r) {
						++ans;
					}
				}
			}
			std::cout << ans << '\n';
		}
	}
}

namespace r1 {
	class Tree {
	private:
		u32 V, K;
		std::vector<std::vector<u32>> e;
		std::vector<std::vector<u32>> p;
		std::vector<u32> dep;
		void delpar(u32 x) {
			auto it = e[x].begin();
			while (it != e[x].end() && *it != p[0][x]) {
				++it;
			}
			if (it != e[x].end()) {
				e[x].erase(it);
			}
			for (u32 i : e[x]) {
				p[0][i] = x;
				delpar(i);
			}
		}
		void caldep(u32 x) {
			for (u32 i : e[x]) {
				dep[i] = dep[x] + 1;
				caldep(i);
			}
		}
	public:
		Tree(u32 _n) : V(_n), K(20), e(_n, std::vector<u32>()), p(K, std::vector<u32>(_n, 0)), dep(_n, 0) {}
		void read() {
			for (u32 i = 0; i < V - 1; ++i) {
				u32 u, v;
				std::cin >> u >> v;
				--u, --v;
				e[u].emplace_back(v);
				e[v].emplace_back(u);
			}
		}
		void build() {
			delpar(0);
			caldep(0);
			for (u32 k = 1; k < K; ++k) {
				for (u32 i = 0; i < V; ++i) {
					p[k][i] = p[k - 1][p[k - 1][i]];
				}
			}
		}
		u32 LCA(u32 x, u32 y) {
			if (dep[x] < dep[y]) {
				std::swap(x, y);
			}
			#ifdef D
			std::cerr << "LCA(" << x << ',' << y << ")\n";
			#endif
			for (u32 k = K - 1; k != 0xffffffff; --k) {
				if (dep[p[k][x]] >= dep[y]) {
					x = p[k][x];
				}
			}
			#ifdef D
			std::cerr << "LCA(" << x << ',' << y << ")\n";
			#endif
			if (x == y) {
				return x;
			}
			for (u32 k = K - 1; k != 0xffffffff; --k) {
				if (p[k][x] != p[k][y]) {
					x = p[k][x], y = p[k][y];
					#ifdef D
					std::cerr << "jujmp to " << x << ',' << y <<std::endl;
					#endif
				}
			}
			return p[0][x];
		}
		u32 dis(u32 x, u32 y) { return dep[x] + dep[y] - 2 * dep[LCA(x, y)]; }
	};
	void slv() {
		u32 n;
		std::cin >> n;
		Tree T(n);
		T.read();
		T.build();
		u32 q;
		std::cin >> q;
		while (q--) {
			u32 s, t, ox, oy, r;
			std::cin >> s >> t >> ox >> oy >> r;
			--s, --t;
			if (ox > oy) {
				std::swap(s, t);
				std::swap(ox, oy);
			}
			u32 ans = 0;
			if (ox == 1 && oy == 1) {
				ans = T.dis(s, t) + 1;
				#ifdef D
				std::cerr << s << ' ' << t << " dis=" << T.dis(s, t) << std::endl;
				#endif
			} else if (ox == 0 && oy == 0) {
				ans = (s == t);
			} else {
				ans = 1;
			}
			std::cout << ans << '\n';
		}
	}
}

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	u32 c;
	std::cin >> c;
	if (c == 1) {
		A::slv();
	} else if (c == 2) {
		r1::slv();
	}
	return 0;
}
