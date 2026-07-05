#include <bits/stdc++.h>
using namespace std;
constexpr int N = 250;
int c, t;
int n, m;
int a[N + 5], b[N + 5];
void solve() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) cin >> b[i];
	if (c == 3) {
		int sum = 0;
		for (int i = 1; i <= n; i++) sum ^= a[i];
		if (sum == b[1]) {
			cout << "YES\n";
			for (int i = 1; i <= n - m; i++) cout << "1 ";
			cout << '\n';
		} else cout << "NO\n";
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> c >> t;
	while (t--) solve();
	return 0;
}

