#include <bits/stdc++.h>
using namespace std;

inline long long read(void) {
	long long x = 0, f = 1; char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-') f = -1;
		c = getchar();
	}
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + c - 48, c = getchar();
	return x * f;
}

long long c, t, n, m, a[10000], b[10000];
const int qwq = 2000;
bool flag = 0;
vector<long long> opt;

void dfs (long long l, long long r) {
	if (r - l + 1 == m) {
		for (int i = l; i <= r; i++) if (a[i] != b[i - l + qwq]) return;
		puts("Yes");
		for (auto i : opt) printf("%lld ", i);
		putchar('\n');
		flag = 1;
		return;
	}
	if (r - l == 1) return;
	long long aa = a[l], _a = a[l + 1];
	a[r + 1] = a[l] ^ a[l + 1];
	opt. push_back(1);
	dfs(l + 2, r + 1);
	opt. pop_back();
	if (flag) return;
	a[l] = aa, a[l + 1] = _a;
	aa = a[r], _a = a[r - 1];
	a[l - 1] = a[r] ^ a[r - 1];
	opt. push_back(2);
	dfs(l - 1, r - 2);
	opt. pop_back();
	if (flag) return;
	a[r] = aa, a[r - 1] = _a;
}

int main(void) {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	c = read(), t = read();
	while (t--) {
		n = read(), m = read();
		for (int i = qwq; i < qwq + n; i++) a[i] = read();
		for (int i = qwq; i < qwq + m; i++) b[i] = read();
		flag = 0;
		dfs(qwq, qwq + n - 1);
		if (!flag) puts("No");
	}
	return 0;
}
