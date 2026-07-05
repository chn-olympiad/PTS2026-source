#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

int main() {
	std::freopen("string.in", "r", stdin);
	std::freopen("string.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int c, t;
	std::cin >> c >> t;

	auto solve = [&]() -> void {
		int n, k;
		std::cin >> n >> k;

		std::string s;
		std::cin >> s;

		if (c <= 3) {
			for (int i = n; i <= 15; i++) {
				for (int j = 0; j < 1 << i; j++) {
					bool hav = 0;
					int tot = 0;
					for (int l = 0; l < i; l++) {
						bool state = 0;
						for (int r = l + 1; r <= i; r++) {
							if (!state) {
								if (s[r - 1 - l] - '0' != (j >> (r - 1) & 1)) {
									state = 1;
									if (s[r - 1 - l] - '0' < (j >> (r - 1) & 1)) {
										break;
									}
								} else if (r - l == n) {
									hav = 1;
									break;
								}
							}
							++tot;
						}
					}
					if (hav && tot == k) {
						for (int k = 0; k < i; k++) {
							std::cout << (j >> k & 1);
						}
						std::cout << "\n";
						return;
					}
				}
			}
			std::cout << "Impossible\n";

			return;
		}

		if (c <= 6) {
			auto calc = [&](int len) -> int {
				return len < n ? len * (len + 1) / 2 : n * (n - 1) / 2 + (n - 1) * (len - n + 1);
			};

			std::vector<int> dp(k + 1, 1 << 27), prv(k + 1, -1);
			for (int i = n; calc(i) <= k; i++) {
				dp[calc(i)] = i;
			}
			for (int i = 1; calc(i) <= k; i++) {
				for (int j = calc(i); j <= k; j++) {
					if (dp[j] > dp[j - calc(i)] + (i + 1)) {
						dp[j] = dp[j - calc(i)] + (i + 1);
						prv[j] = j - calc(i);
					}
				}
			}
			if (dp[k] == (1 << 27)) {
				std::cout << "Impossible\n";
			} else {
				for (; ~prv[k]; k = prv[k]) {
					for (int i = 0; i < dp[k] - dp[prv[k]] - 1; i++) {
						std::cout << "0";
					}
					std::cout << "1";
				}
				for (int i = 0; i < dp[k]; i++) {
					std::cout << "0";
				}
				std::cout << "\n";
			}

			return;
		}
	};

	for (; t--; ) {
		solve();
	}

	return 0;
}
