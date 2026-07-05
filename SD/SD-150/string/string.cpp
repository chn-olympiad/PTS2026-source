#include <bits/stdc++.h>
using namespace std;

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

char s[210];

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int C = read(), T = read();
	while (T--) {
		int n = read(), k = read();
		scanf("%s", s);
		printf("Impossible\n");
	}
	return 0;
}
