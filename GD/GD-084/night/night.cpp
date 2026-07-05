#include <stdio.h>
#include <iostream>
#include <memory.h>

constexpr int N = 250 + 5;
int n;
int m;
int a[N];
int b[N];
int c[N * 3];
int ans[N];

bool dfs(const int l, const int r)
{
	if (r - l + 1 == m) {
		for (int i = 1; i <= m; ++i)
			if (b[i] != c[l + i - 1])
				return false;
		return true;
	}
	const int x = c[l];
	c[r + 1] = x ^ c[l + 1];
	if (dfs(l + 2, r + 1)) {
		ans[n - (r - l + 1) + 1] = 1;
		return true;
	}
	c[l] = x;
	c[l + 1] = c[r + 1] ^ x;
	const int y = c[r];
	c[l - 1] = c[r - 1] ^ y;
	if (dfs(l - 1, r - 2)) {
		ans[n - (r - l + 1) + 1] = 2;
		return true;
	}
	c[r] = y;
	c[r - 1] = c[l - 1] ^ y;
	return false;
}

int main()
{
	std::iostream::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cerr.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int cc;
	std::cin >> cc;
	int T;
	std::cin >> T;
	while (T--) {
		std::cin >> n;
		std::cin >> m;
		for (int i = 1; i <= n; ++i)
			std::cin >> a[i];
		for (int i = 1; i <= m; ++i)
			std::cin >> b[i];
		if (n <= 16) {
			memcpy(c + n, a + 1, n * sizeof(int));
			if (dfs(n, n * 2 - 1)) {
				std::cout << "Yes\n";
				for (int i = 1; i <= n - m; ++i)
					std::cout << ans[i] << ' ';
				std::cout << '\n';
			} else {
				std::cout << "No\n";
			}
		} else if (m == 1) {
			int x = 0;
			for (int i = 1; i <= n; ++i)
				x ^= a[i];
			if (x == b[1]) {
				std::cout << "Yes\n";
				for (int i = 1; i <= n - 1; ++i)
					std::cout << "1 ";
				std::cout << "\n";
			} else {
				std::cout << "No\n";
			}
		}
	}
	return 0;
}

