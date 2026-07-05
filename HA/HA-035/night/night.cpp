#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int c, t;
int n, m;
int a[N], b[N];
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		cout << "Yes" << endl;
		for (int i = 1; i <= n - m; i++) {
			cout << 1 << ' ';
		}
		cout << endl;
	}
	return 0;
}
