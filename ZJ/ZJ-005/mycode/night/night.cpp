#include <bits/stdc++.h>
using namespace std;
const int N = 1e6 + 10;
int c, t, a[N], n, m, b[N];
deque<int> q;
inline void work() {
	cin >> n >> m;
	int xsum = 0;
	for (int i = 1; i <= n; i++) cin >> a[i], xsum ^= a[i];
	for (int i = 1; i <= m; i++) cin >> b[i];
	if (m == 1) {
		if (xsum == b[1]) {
		for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
			cout << '\n';
			cout << "Yes\n";
		} else cout << "No\n";
		return;
	}
	for (int i = 0; i < (1 << n - m); i++) {
		while (q.size()) q.pop_back();
		for (int j = 1; j <= n; j++) q.push_back(a[j]);
		for (int c = 0; c < n - m; c++)
			if (i >> c & 1 ^ 1) {
				int a = q.front();
				q.pop_front();
				int b = q.front();
				q.pop_front();
				q.push_back(a ^ b);
			} else {
				int a = q.back();
				q.pop_back();
				int b = q.back();
				q.pop_back();
				q.push_front(a ^ b);				
			}
		// while (q.size()) {
			// cout << "????" << q.front() << ' ';
			// q.pop_front();
		// }
		bool fl = 1;
		for (int i = 1; i <= m; i++) {
			if (q.front() != b[i]) fl = 0;
				q.pop_front();
		}
		if (fl) {
			cout << "Yes" << endl;
			for (int j = 0; j < n - m; j++) cout << (i >> j & 1) + 1 << ' ';
			cout << endl;
		return;
		}
	}
	cout << "No" << endl;
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> c >> t;
	while (t--) work();
	return 0;
}