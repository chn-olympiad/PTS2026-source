#include <bits/stdc++.h>
using namespace std;
const int N = 300;

int read() {
	int x = 0, f = 1; char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-') f = -1;
		c = getchar();
	}
	while ('0' <= c && c <= '9') {
		x = (x << 3) + (x << 1) + c - '0';
		c = getchar();
	}
	return x * f;
}

int n, m;
int a[N * 3], b[N], pth[N], l, r;

bool dfs(int t) {
	if (t == 0) {
		for (int i = 1, j = l; i <= m; ++i, ++j) {
			if (a[j] != b[i])
				return false;
		}
		return true;
	}
	int x, y;
	x = a[l], y = a[l + 1];
	l += 2;
	a[++r] = x ^ y;
	pth[t] = 1;
	if (dfs(t - 1)) return true;
	a[l - 1] = y, a[l - 2] = x;
	l -= 2; --r;
	
	x = a[r], y = a[r - 1];
	r -= 2;
	a[--l] = x ^ y;
	pth[t] = 2;
	if (dfs(t - 1)) return true;
	a[r + 2] = x, a[r + 1] = y;
	r += 2; ++l;
	return false;
}

void solve1() {
	int T = read();
	while (T--) {
		n = read(), m = read();
		l = n + 1, r = n;
		for (int i = 0; i < n; ++i) {
			a[l + i] = read();
			++r;
		}
		for (int i = 1; i <= m; ++i)
			b[i] = read();
		if (dfs(n - m)) {
			printf("Yes\n");
			for (int i = n - m; i >= 1; --i) {
				printf("%d ", pth[i]);
			}
			printf("\n");
		} else {
			printf("No\n");
		}
	}
}

void solve2() {
	int T = read();
	while (T--) {
		n = read(), m = read();
		int x = 0, y = 0;
		for (int i = 1; i <= n; ++i) {
			x ^= read();
		}
		for (int j = 1; j <= m; ++j) {
			y ^= read();
		}
		if (x == y) {
			printf("Yes\n");
			for (int i = 1; i <= n - m; ++i) {
				printf("1 ");
			}
			printf("\n");
		} else {
			printf("No\n");
		}
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int C = read();
	if (C == 1 || C == 2) {
		solve1();
	} else {
		solve2();
	}
	return 0;
}
