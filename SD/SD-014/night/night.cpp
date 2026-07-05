// Win@2026SX_Day1#AK!

#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

namespace bf {
void solve() {
	int n, m;
	std::cin >> n >> m;
	
	std::vector<int> a(n), b(m);
	for (int i = 0; i < n; i ++) {
		std::cin >> a[i];
	}
	for (int i = 0; i < m; i ++) {
		std::cin >> b[i];
	}
	
	for (int s = 0; s < 1 << (n - m); s ++) {
		std::deque<int> q;
		for (int i = 0; i < n; i ++) {
			q.push_back(a[i]);
		}
		for (int i = 0; i < n - m; i ++) {
			if (s >> i & 1) {
				int x = 0;
				x ^= q.back();
				q.pop_back();
				x ^= q.back();
				q.pop_back();
				q.push_front(x);
			} else {
				int x = 0;
				x ^= q.front();
				q.pop_front();
				x ^= q.front();
				q.pop_front();
				q.push_back(x);
			}
		}
		bool same = true;
		for (int i = 0; i < m; i ++) {
			if (q[i] != b[i]) {
				same = false;
				break;
			}
		}
		if (same) {
			std::cout << "Yes\n";
			for (int i = 0; i < n - m; i ++) {
				std::cout << 1 + (s >> i & 1) << ' ';
			}
			std::cout << '\n';
			return;
		}
	}
	std::cout << "No\n";
}
}

namespace subtaskm1 {
void solve() {
	int n, m;
	std::cin >> n >> m;
	
	std::vector<int> a(n), b(m);
	for (int i = 0; i < n; i ++) {
		std::cin >> a[i];
	}
	for (int i = 0; i < n; i ++) {
		std::cin >> b[i];
	}
	
	int sA = 0, sB = b[0];
	for (int i = 0; i < n; i ++) {
		sA ^= a[i];
	}
	
	if (sA != sB) {
		std::cout << "No\n";
		return;
	}
	std::cout << "Yes\n";
	for (int i = 0; i < n - m; i ++) {
		std::cout << 1 << ' ';
	}
	std::cout << '\n';
}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.tie(nullptr);
	
	int c, t;
	std::cin >> c >> t;
	
	while (t --) {
		if (c == 0) {
			bf::solve();
		}
		if (1 <= c && c <= 2) {
			bf::solve();
		}
		if (c == 3) {
			subtaskm1::solve();
		}
	}
	
	return 0;
}
