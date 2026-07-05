#include <cstdint>
#include <iostream>
#include <queue>
#include <vector>

#ifdef D
#include <iomanip>
#endif

using u32 = uint32_t;
using u64 = uint64_t;
using i32 = int32_t;
using i64 = int64_t;

namespace srh {
	bool eq(std::vector<u32> &x, std::deque<u32> &y) {
		for (u32 i : x) {
			if (y.front() != i) {
				return false;
			}
			y.pop_front();
		}
		return true;
	}
	void slv() {
		u32 n, m;
		std::cin >> n >> m;
		std::deque<u32> a;
		for (u32 i = 0, t; i < n; ++i) {
			std::cin >> t;
			a.emplace_back(t);
		}
		std::vector<u32> b(m);
		for (u32 i = 0; i < m; ++i) {
			std::cin >> b[i];
		}
		for (u32 S = 0; !(S >> (n - m)); ++S) {
			auto c = a;
			for (u32 i = 0; i < n - m; ++i) {
				if (!((S >> i) & 1)) {
					u32 u = c.front();
					c.pop_front();
					u32 v = c.front();
					c.pop_front();
					c.emplace_back(u ^ v);
				} else {
					u32 u = c.back();
					c.pop_back();
					u32 v = c.back();
					c.pop_back();
					c.emplace_front(u ^ v);
				}
			}
			if (eq(b, c)) {
				std::cout << "Yes\n";
				for (u32 i = 0; i < n - m; ++i) {
					std::cout << ((S >> i) & 1) + 1 << ' ';
				}
				std::cout << '\n';
				return;
			}
		}
		std::cout << "No\n";
	}
}

namespace m1 {
	void slv() {
		u32 n, m, a = 0, b;
		std::cin >> n >> m;
		for (u32 i = 0; i < n; ++i) {
			u32 t;
			std::cin >> t;
			a ^= t;
		}
		std::cin >> b;
		if (a != b) {
			std::cout << "No\n";
		} else {
			std::cout << "Yes\n";
			for (u32 i = 0; i < n - m; ++i) {
				std::cout << "1 ";
			}
			std::cout << '\n';
		}
	}
}

namespace bsdsdb {
	void slv(u32 c) {
		if (c <= 2) {
			srh::slv();
		} else if (c <= 3) {
			m1::slv();
		}
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	#ifdef D
	std::cerr << std::fixed << std::setprecision(6);
	#endif
	u32 c, T;
	std::cin >> c >> T;
	while (T--) {
		bsdsdb::slv(c);
	}
	return 0;
}
