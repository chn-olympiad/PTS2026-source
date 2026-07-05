#include <bits/stdc++.h>
using namespace std;
const int maxn = 600;
int s[maxn], t[maxn], cop[maxn], ans[maxn], n, m;
bool sol;
void dfs(int x, int l, int r, int m) {
	if (sol) return;
	if (x > n - m) {
		bool sam = 1;
		for (int i = 1; i <= m; i++)
			if (s[l + i - 1] != t[i]) {
				sam = 0;
				break;
			}
		if (sam) {
			puts("Yes");
			for (int i = 1; i <= n - m; i++) printf("%d ", ans[i]);
			puts("");
		}
		sol = 1;
		return;
	}
	for (int i = l - 1; i <= r + 1; i++) cop[i] = s[i];
	s[l + 1] = s[r] ^ s[r - 1];
	ans[x] = 2;
	dfs(x - 1, l - 1, r - 2, m);
	for (int i = l - 1; i <= r + 1; i++) s[i] = cop[i];
	s[r + 1] = s[l] ^ s[l + 1];
	ans[x] = 1;
	dfs(x + 1, l + 2, r + 1, m);
	for (int i = l - 1; i <= r + 1; i++) s[i] = cop[i];	
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, T;
	scanf("%d%d", &c, &T);
	while (T--) {
		sol = 0;
		scanf("%d%d", &n, &m);
		for (int i = 1; i <= n; i++) scanf("%d", s + i);
		for (int i = 1; i <= m; i++) scanf("%d", t + i);
		if (c == 3) {
			int x = 0;
			for (int i = 1; i <= n; i++) x ^= s[i];
			if (x == t[1]) {
				puts("Yes");
				for (int i = 1; i < n; i++) printf("1 ");
				puts("");
			} else puts("No");
		} else {
			for (int i = 1; i <= n; i++) s[100 + i] = s[i], s[i] = 0;
			dfs(1, 101, 100 + n, m);
			if (!sol) puts("No");
		}
		memset(s, 0, sizeof s);
		memset(t, 0, sizeof t);
		memset(ans, 0, sizeof ans);
	}
	return 0;
}