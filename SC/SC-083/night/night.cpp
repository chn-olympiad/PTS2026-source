#include <iostream>
#include <deque>
using namespace std;

int read() {
	int x = 0;
	char c = getchar();
	while (!isdigit(c)) {
		c = getchar();
	}
	while (isdigit(c)) {
		x = x * 10 + (c & 15), c = getchar();
	}
	return x;
}

int c, t, n, m, a[251], b[251];

void init() {
	n = read(), m = read();
	for (int i = 1; i <= n; ++i) {
		a[i] = read();
	}
	for (int i = 1; i <= m; ++i) {
		b[i] = read();
	}
}

void calculate() {
	if (c <= 2) {
		int d = n - m;
		deque<int> t(b + 1, b + m + 1);
		for (int S = 0; S < (1 << d); ++S) {
			deque<int> q(a + 1, a + n + 1);
			for (int i = 0; i < d; ++i) {
				int x, y;
				if (S >> i & 1) {
					x = q.back(), q.pop_back(), y = q.back(), q.pop_back();
					q.push_front(x ^ y);
					
				} else {
					x = q.front(), q.pop_front(), y = q.front(), q.pop_front();
					q.push_back(x ^ y);
				}
			}
			if (t == q) {
				puts("Yes");
				for (int i = 0; i < d; ++i) {
					printf("%d ", (S >> i & 1) + 1);
				}
				puts("");
				return;
			}
		}
		puts("No");
		return;
	} else if (m == 1) {
		int t = 0;
		for (int i = 1; i <= n; ++i) {
			t ^= a[i];
		}
		if (t == b[1]) {
			puts("Yes");
			for (int i = 1; i < n; ++i) {
				printf("1 ");
			}
			puts("");
		} else {
			puts("No");
		}
	} else if (m == 2) {
		int t = 0;
		for (int i = 1; i <= n; ++i) {
			t ^= a[i];
		}
		for (int i = 1, p = 0; i < n; ++i) {
			p ^= a[i];
			if (p == b[2] and (t ^ p) == b[1]) {
				puts("Yes");
				for (int j = 1; j < i; ++j) {
					printf("1 ");
				}
				for (int j = 1; j < n - i; ++j) {
					printf("2 ");
				}
				puts("");
				return;
			}
		}
		puts("NO");
	}
}

void solve() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	c = read(), t = read();
	while (t--) {
		init(), calculate();
	}
}

int main() {
	solve();
	return 0;
}