#include <iostream>
#include <cstring>
#include <cstdio>

const int N = 260;
int n, m, a[N], b[N];
int _[N + N], *c = (_ + N);

namespace solve1 {
	void Main() {
		int all = 1 << (n - m);
		for (int s = 0; s < all; s++) {
			for (int i = 1; i <= n; i++) c[i] = a[i];
			int l = 1, r = n;
			for (int i = 0; i < n - m; i++) {
				int opt = (s >> i & 1);
				if (opt) {
					int val = c[r] ^ c[r - 1];
					r -= 2, l--; c[l] = val;
				} else {
					int val = c[l] ^ c[l + 1];
					l += 2, r++; c[r] = val;
				}
			}
			bool flag = true;
			for (int i = l, j = 1; i <= r; j++, i++) 
				if (c[i] != b[j]) flag = false;
			if (flag) {
				std::cout << "Yes\n";
				for (int i = 0; i < n - m; i++)
					std::cout << (s >> i & 1) + 1 << ' ';
				std::cout << '\n';
				return ;
			}
		}
		std::cout << "No\n";
		return ;
	}
}

void Main() {
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) 
		std::cin >> a[i];
	for (int i = 1; i <= m; i++) std::cin >> b[i];
	if (n <= 16) return solve1::Main();
	int ans1 = 0, ans2 = 0;
	for (int i = 1; i <= n; i++) ans1 ^= a[i];
	for (int i = 1; i <= m; i++) ans2 ^= b[i];
	if (ans1 == ans2) {
		std::cout << "Yes\n";
		for (int i = 1; i <= n - m; i++) std::cout << 1 << ' ';
		std::cout << '\n';
	} else std::cout << "No\n";
	
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int type, T = 1;
	std::cin >> type >> T;
	while (T--) Main();
	return 0;
}
