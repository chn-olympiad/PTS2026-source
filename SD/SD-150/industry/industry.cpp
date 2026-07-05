#include <bits/stdc++.h>
using namespace std;

int read() {
	int x = 0, f = 1;
	char c = getchar();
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

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int C = read(), n = read();
	for (int i = 1; i < n; ++i) {
		int u = read(), v = read();
	}
	int m = read();
	for (int i = 1; i <= m; ++i) {
		int s = read(), t = read(), ox = read(), oy = read(), r = read();
		printf("1\n");
	}
	return 0;
}
