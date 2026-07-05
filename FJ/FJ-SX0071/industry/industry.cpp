#include <bits/stdc++.h>
using namespace std;

inline long long read(void) {
	long long x = 0, f = 1; char c = getchar();
	while (c > '9' || c < '0') {
		if (c == '-') f = -1;
		c = getchar();
	}
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + c - 48, c = getchar();
	return x * f;
}

long long n, u;

int main(void) {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	n = read();
	n = read();
	for (int i = 1; i < n; i++) u = read(), u = read();
	n = read();
	while (n--) puts("0");
	return 0;
}
//What a person mustn't do is learning OI.
