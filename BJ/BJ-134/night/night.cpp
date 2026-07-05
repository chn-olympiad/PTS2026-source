#include <bits/stdc++.h>
using namespace std;
const int N = 105;
int c, T, n, m, a[N], b[N], op[N];
bool hav = 0;
bool check(int l, int r) {
	for (int i = 1; i <= m; i++) if (a[l + i - 1] != b[i]) return 0;
	return 1;
}
void dfs(int step, int l, int r) {
	if (hav) return;
	if (step > n - m) {
		if (check(l, r)) {
			cout << "Yes\n", hav = 1;
			for (int i = 1; i <= n - m; i++) cout << op[i] << ' '; cout << '\n';
		}
		return;
	}
	int t;
	op[step] = 1, t = a[r + 1], a[r + 1] = (a[l] ^ a[l + 1]), dfs(step + 1, l + 2, r + 1), a[r + 1] = t;
	op[step] = 2, t = a[l - 1], a[l - 1] = (a[r - 1] ^ a[r]), dfs(step + 1, l - 1, r - 2), a[l - 1] = t;
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> c >> T;
	while (T--) {
		cin >> n >> m;
		for (int i = n + 1; i <= 2 * n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		hav = 0, dfs(1, n + 1, 2 * n);
		if (!hav) cout << "No\n";
	}
	return 0;
}