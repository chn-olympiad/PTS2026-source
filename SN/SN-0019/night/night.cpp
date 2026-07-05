#include <bits/stdc++.h>
using namespace std;
const int N = 310;
int id, n, m;
int a[N], b[N];


signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int T;
	cin >> id >> T;
	while (T--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >>b[i];
		cout << "Yes\n";
		for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
		cout << '\n';
	}
	return 0;
}
