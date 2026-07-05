#include <bits/stdc++.h>
//#define ONLINE_JUDGE
#define FILENAME "night" 

typedef long long ll;
constexpr int N = 250 + 5;
int n, m, C;
int a[N], b[N];
std::deque<int> vec;

void solve() {
	std::cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		std::cin >> a[i];
	}
	for (int i = 1; i <= m; ++i) {
		std::cin >> b[i];
	}
	if (C <= 2) {
		int len = n - m, i;
		bool flag = 0;
		for (i = 0; i < (1 << len); ++i) {
			vec.clear();
			for (int i = 1; i <= n; ++i) vec.push_back(a[i]);
			bool now = 1;
			for (int j = 0; j < len; ++j) {
//				for (auto x : vec) std::cerr << x << " ";
//				std::cerr << "DEB\n";
				if (i & (1 << j)) {
					int a = vec.back(); vec.pop_back();
					int b = vec.back(); vec.pop_back();
					vec.push_front(a ^ b);
					
				} else {
					int a = vec.front(); vec.pop_front();
					int b = vec.front(); vec.pop_front();
					vec.push_back(a ^ b);
				}
			}
			for (int j = 1; j <= m; ++j) {
				if (vec.front() != b[j]) {
					now = 0;
					break;
				}
				vec.pop_front();
			}
			if (now) {
				flag = 1;
				break;
			}
		}
		if (!flag) std::cout << "No\n";
		else {
			std::cout << "Yes\n";
			for (int j = 0; j < len; ++j) {
				std::cout << ((i >> j) & 1) + 1 << " ";
			}
			std::cout << "\n";
		}
	} else if (C == 3) {
		int sum = 0;
		for (int i = 1; i <= n; ++i) sum ^= a[i];
		if (sum != b[1]) std::cout << "No\n";
		else {
			std::cout << "Yes\n";
			for (int i = 1; i < n; ++i) std::cout << "1 ";
			std::cout << "\n";
		}
	}
}

signed main() {
#ifndef ONLINE_JUDGE
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
#endif
	
	std::cin.tie(0);
	std::cout.tie(0);
	std::ios::sync_with_stdio(0);
	
	int _ = 1;
	std::cin >> C >> _;
	while (_--) solve();
	
	return 0;
}

