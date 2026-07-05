#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

int main() {
	std::freopen("night.in", "r", stdin);
	std::freopen("night.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int c, t;
	std::cin >> c >> t;

	auto solve = [&]() -> void {
		int n, m;
		std::cin >> n >> m;

		std::vector<int> a(n);
		for (int i = 0; i < n; i++) {
			std::cin >> a[i];
		}

		std::vector<int> b(m);
		for (int i = 0; i < m; i++) {
			std::cin >> b[i];
		}

		if (c <= 2) {
			for (int i = 0; i < 1 << (n - m); i++) {
				std::deque<int> dq(a.begin(), a.end());
				for (int j = 0; j < n - m; j++) {
					if (~i >> j & 1) {
						int x = dq.front(); dq.pop_front();
						int y = dq.front(); dq.pop_front();
						dq.push_back(x ^ y);
					} else {
						int x = dq.back(); dq.pop_back();
						int y = dq.back(); dq.pop_back();
						dq.push_front(x ^ y);
					}
				}
				bool flag = true;
				for (int j = 0; j < m && flag; j++) {
					flag = flag && dq[j] == b[j];
				}
				if (flag) {
					std::cout << "Yes\n";
					for (int j = 0; j < n - m; j++) {
						std::cout << (i >> j & 1) + 1 << " ";
					}
					std::cout << "\n";
					return;
				}
			}
			std::cout << "No\n";
			return;
		}

		int xsum = 0;
		for (int i = 0; i < n; i++) {
			xsum ^= a[i];
		}
		if (xsum != b[0]) {
			std::cout << "No\n";
		} else {
			std::cout << "Yes\n";
			for (int i = 0; i < n - m; i++) {
				std::cout << "1 ";
			}
			std::cout << "\n";
		}
	};

	for (; t--; ) {
		solve();
	}

	return 0;
}
