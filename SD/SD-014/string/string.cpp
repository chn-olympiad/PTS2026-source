// Win@2026SX_Day1#AK!

#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

namespace bf {
void solve() {
	int n, k;
	std::cin >> n >> k;
	
	std::string str;
	std::cin >> str;
	
	int len = 1;
	while (len < 16) {
		for (int s = 0; s < 1 << len; s ++) {
			int cnt = 0;
			bool ok = false;
			for (int l = 0; l < len; l ++) {
				int r = l;
				while (r - l < n && r < len && str[r - l] - '0' == (s >> r & 1)) {
					++ r;
				}
				if (r - l == n) {
					ok = true;
					cnt += n - 1;
				} else {
					if (r < len && !(s >> r & 1)) {
						cnt += len - l;
					} else {
						cnt += r - l;
					}
				}
			}
			if (ok && cnt == k) {
				for (int i = 0; i < len; i ++) {
					std::cout << (s >> i & 1);
				}
				std::cout << '\n';
				return;
			}
		}
		++ len;
	}
	std::cout << "Impossible\n";
}
}

namespace subtaskB {
constexpr int inf = 1E9;

void solve() {
	int n, k;
	std::cin >> n >> k;
	
	std::string s;
	std::cin >> s;
	
	if (n == 1) {
		if (k == 0) {
			std::cout << "0\n";
			return;
		}
		std::cout << "Impossible\n";
		return;
	}
	
	const int least = n * (n + 1) / 2 - 1;
	if (k < n * (n + 1) / 2 - 1) {
		std::cout << "Impossible\n";
		return;
	}
	k -= least;
	std::vector<std::array<int, 2>> ws;
	int sum = 0;
	for (int i = 0; i < n; i ++) {
		ws.push_back({i * (i + 1) / 2, i + 1});
		sum += i * (i + 1) / 2;
	}
	ws.push_back({n - 1, 1});
	
	std::vector<std::array<int, 2>> f(sum + 1, {inf, -1});
	f[0] = {0, -1};
	for (int i = 0; i <= n; i ++) {
		for (int j = ws[i][0]; j <= sum; j ++) {
			if (f[j - ws[i][0]][0] + ws[i][1] < f[j][0]) {
				f[j][0] = f[j - ws[i][0]][0] + ws[i][1];
				f[j][1] = i;
			}
		}
	}
	
	int minlen = n;
	while (k > sum) {
		k -= n - 1;
		++ minlen;
	}
	
	while (k) {
		if (f[k][1] == n) {
			++ minlen;
		} else {
			for (int i = 0; i < f[k][1]; i ++) {
				std::cout << 0;
			}
			std::cout << 1;
		}
		k -= ws[f[k][1]][0];
	}
	
	for (int i = 0; i < minlen; i ++) {
		std::cout << 0;
	}
	std::cout << '\n';
}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);
	
	int c, t;
	std::cin >> c >> t;
	
	while (t --) {
		if (c == 0) {
			subtaskB::solve();
		}
		if (1 <= c && c <= 3) {
			bf::solve();
		}
		if (4 <= c && c <= 6) {
			subtaskB::solve();
		}
	}
	
	return 0;
}
