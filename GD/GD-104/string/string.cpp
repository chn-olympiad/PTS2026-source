#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#ifdef D
#include <iomanip>
#endif

using u32 = uint32_t;
using u64 = uint64_t;
using i32 = int32_t;
using i64 = int64_t;


namespace two {
	bool issub(std::string &s, std::string &t) {
		for (u32 i = 0; i + s.size() - 1 < t.size(); ++i) {
			if (t.substr(i, s.size()) == s) {
				return true;
			}
		}
		return false;
	}
	u32 cnt(std::string &s, std::string &t) {
		u32 ret = 0;
		for (u32 l = 0; l < t.size(); ++l) {
			for (u32 r = l; r < t.size() && r < l + s.size(); ++r) {
				if (t[r] > s[r - l]) {
					break;
				}
				if (t[r] < s[r - l]) {
					ret += t.size() - r;
					break;
				}
				if (r - l + 1 < s.size()) {
					++ret;
				}
			}
		}
		return ret;
	}
	void slv(u32 n, u32 k, std::string &s) {
		for (u32 l = n; l <= 15; ++l) {
			for (u32 S = 0; !(S >> l); ++S) {
				std::string t;
				t.resize(l);
				for (u32 i = 0; i < l; ++i) {
					if ((S >> i) & 1) {
						t[i] = '1';
					} else {
						t[i] = '0';;
					}
				}
				if (issub(s, t) == false || cnt(s, t) != k) {
					continue;
				}
				std::cout << t << '\n';
				return;
			}
		}
		std::cout << "Impossible\n";
	}
}

namespace B {
	void slv(u32 n, u32 k, std::string &s) {
		#ifdef D
		std::cerr << n << ' ' << k << std::endl;
		#endif
		if (n * (n - 1) / 2 + n - 1 > k) {
			std::cout << "Impossible\n";
			return;
			}
		std::vector<u32> dp(k + 1, 0x3f3f3f3f), pred(k + 1, -1);
		dp[0] = 0;
		for (u32 i = 1; i <= k; ++i) {
			for (u32 l = 1;; ++l) {
				u32 t;
				if (l < n) {
					t = l * (l + 1) / 2;
				} else {
					t = n * (n - 1) / 2 + (l - n + 1) * (n - 1);
				}
				if (t > i) {
					break;
				}
				if (dp[i - t] + l + 1 < dp[i]) {
					dp[i] = dp[i - t] + l + 1;
					pred[i] = l;
				}
			}
		}
		std::vector<u32> ans;
		while (k) {
			u32 l = pred[k];
			u32 t;
				if (l < n) {
					t = l * (l + 1) / 2;
				} else {
					t = n * (n - 1) / 2 + (l - n + 1) * (n - 1);
				}
			ans.emplace_back(l);
			k -= t;			
		}
		for (auto it = ans.begin(); it != ans.end(); ++it) {
			for (u32 j = 0; j < *it; ++j) {
				std::cout << '0';
			}
			if (it != std::prev(ans.end())) {
				std::cout << '1';
			}
		}
		std::cout << '\n';
	}
}

namespace bsdsdb {
	void slv(u32 c) {
		u32 n, k;
		std::string s;
		std::cin >> n >> k >> s;
		if (c <= 3) {
			two::slv(n, k, s);
		} else if (c <= 6) {
			B::slv(n, k, s);
		}
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	#ifdef D
	std::cerr << std::fixed << std::setprecision(6);
	#endif
	u32 c, T;
	std::cin >> c >> T;
	// T = 1;
	while (T--) {
		#ifdef D
		std::cerr << "------------------------------------\n";
		#endif
		bsdsdb::slv(c);
	}
	return 0;
}
