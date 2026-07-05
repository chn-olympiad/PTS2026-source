#include<bits/stdc++.h>
#define int long long
using namespace std;
int C, T;
int n, m, a[200010], b[200010], tmp[200010], c[200010], tot;
bool bl = 0;
bool check() {
	for (int i = 1; i <= m; i++) {
		if (tmp[i] != b[i]) return 0;
	}
	return 1;
}
void dfs(int x) {
	if (bl == 1) return ;
	if (x == n - m + 1) {
		if (check()) {
			bl = 1;
			return ;
		}
		return ;
	}
	if (bl == 1) return ;
	c[x] = 1;
	int pp[20];
	for (int i = 1; i <= n - x + 1; i++) pp[i] = tmp[i];
	int upd = tmp[1] ^ tmp[2];
	for (int i = 1; i <= n - x; i++) tmp[i] = tmp[i + 2];
	tmp[n - x] = upd;
	dfs(x + 1);
	if (bl == 1) return ;
	c[x] = 2;
	for (int i = 1; i <= n - x + 1; i++) tmp[i] = pp[i];
	upd = tmp[n - x] ^ tmp[n - x + 1];
	for (int i = n - x; i >= 1; i--) tmp[i] = tmp[i - 1];
	tmp[1] = upd;
	dfs(x + 1);
	if (bl == 1) return ;
}
void solve() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		scanf("%lld", &a[i]);
	}
	for (int j = 1; j <= m; j++) {
		scanf("%lld", &b[j]);
	}
	for (int i = 1; i <= n; i++) {
		tmp[i] = a[i];
	}
	if (C > 2) {
		printf("No\n");
		return ;
	}
	tot = 0;
	bl = 0;
	dfs(1);
	if (bl == 1) {
		printf("Yes\n");
		for (int i = 1; i <= n - m; i++) {
			printf("%lld ", c[i]);
		}
		printf("\n");
	}else printf("No\n");
}
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> T;
	while (T--) {
		solve();
	}
}
