#include <bits/stdc++.h>
using namespace std;
const int N = 1000;
int a[N], b[N], ans[N];
int id, n, m, ended;
void dfs(int now, int l, int r) {
	if (ended) return;
	if (now > n - m) {
		for (int i = l; i <= r; i++)
			if (a[i] != b[i - l + 1])
				return;
		puts("Yes");
		for (int i = 1; i <= n - m; i++)
			printf("%d ", ans[i]);
		puts(""); ended = 1; return;
	}
	a[r + 1] = a[l] ^ a[l + 1], ans[now] = 1, dfs(now + 1, l + 2, r + 1);
	a[l - 1] = a[r] ^ a[r - 1], ans[now] = 2, dfs(now + 1, l - 1, r - 2);
}
void work() {
	scanf("%d%d", &n, &m);
	int s = 0;
	for (int i = 1; i <= n; i++)
		scanf("%d", &a[i]), s ^= a[i];
	for (int i = 1; i <= m; i++)
		scanf("%d", &b[i]), s ^= b[i];
	if (s) {puts("No"); return;}
	puts("ok");
	if (n <= 16) {
		for (int i = 100; i < 100 + n; i++)
			a[i] = a[i - 99];
		ended = 0, dfs(1, 100, 99 + n);
		if (!ended) puts("No");
		return;
	}
	puts("Yes");
	while (n > m) printf("1 "), --n;
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int _;
	scanf("%d%d", &id, &_);
	while (_--) work();
	return 0;
}
