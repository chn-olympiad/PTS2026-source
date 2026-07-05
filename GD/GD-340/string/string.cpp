#include <bits/stdc++.h>

const int N = 200 + 7, K = 2000 + 7;

int c, n, k;
char s[N], t[N];

bool check(int len) {
	bool g = false;
	for (int l = 1, r = n; r <= len; ++l, ++r) {
		bool f = true;
		for (int j = l; j <= r; ++j)
			f = f && (s[j - l + 1] == t[j]);
		if (f) {
			g = true;
			break;
		}
	}
	if (!g)
		continue;
	int cnt = 0;
	for (int l = 1; l <= len; ++l) {
		for (int r = l; r <= len; ++r) {
			if (t[r] < s[r - l + 1]) {
				cnt += len - r + 1;
				break;
			} else if (t[r] == s[r - l + 1]) {
				if (r - l + 1 == n)
					break;
				++cnt;
			} else
				break;
		}
	}
	return cnt == k;
}
bool solve1(int len) {
	for (int i = 0; i < (1 << len); ++i) {
		for (int j = 1; j <= len; ++j)
			t[j] = ((i >> (j - 1)) & 1) + '0';
		if (check(len))
			return true;
	}
	return false;
}
void solve2() {
	if (n == 1) {
			if (k == 0)
				std::cout << "0\n";
			else
				std::cout << "Impossible\n";
			return;
		}
		k -= n * (n - 1) / 2;
		if (k % (n - 1) != 0)
			return (std::cout << "Impossible\n"), void();
		k = k / (n - 1) + n - 1;
		if (k < n)
			std::cout << "Impossible\n";
		else {
			for (int i = 1; i <= k; ++i)
				std::cout << "0";
			std::cout << "\n";
			return;
		}
}
void solve() {
	std::cin >> n >> k;
	std::cin >> (s + 1);
	if (1 <= c && c <= 3) {
		for (int i = n; i <= 15; ++i)
			if (solve1(i)) {
				for (int j = 1; j <= i; ++j)
					std::cout << t[j];
				std::cout << "\n";
				return;
			}
		std::cout << "Impossible\n";
	} else if (4 <= c && c <= 6) {
		solve2();
	} else if (7 <= c && c <= 12) {
		int p = 0, q = 0;
		while (s[1 + p] == '0')
			++p;
		while (s[n - q] == '1')
			++q;
		if (p == n)
			return solve2();
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	std::ios::sync_with_stdio(false), std::cin.tie(nullptr);
	int t;
	std::cin >> c >> t;
	while (t--)
		solve();
}
