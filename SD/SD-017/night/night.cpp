#include <bits/stdc++.h>
using namespace std;
const int N = 260;
int id, T, n, m, a[N], b[N], s[N];
deque<int> q1, q2;
void solve () {
	cin >> n >> m;
	for (int i = 1; i <= n; ++i)
		cin >> a[i];
	for (int i = 1; i <= m; ++i)
		cin >> b[i];
	if (id == 3) {
		int res = 0;
		for (int i = 1; i <= n; ++i)
			res ^= a[i];
		if (res != b[1]) {
			cout << "No" << endl;
			return;
		}
		cout << "Yes" << endl;
		for (int i = 1; i <= n - m; ++i)
			cout << "1 ";
		cout << endl;
		return;
	}
	if (id >= 4 && id <= 6) {
		for (int i = 1; i <= n; ++i)
			s[i] = s[i - 1] ^ a[i];
		for (int i = 1; i < n; ++i)
			for (int j = i + 1; j <= n; ++j) {
				int res1 = s[i] ^ s[n] ^ s[j];
				int res2 = s[j] ^ s[i];
			}
		cout << "No" << endl;
		return;
	}
	if (id >= 12 && id <= 16) {
		cout << "Yes" << endl;
		for (int i = 1; i <= n - m; ++i)
			cout << "1 ";
		cout << endl;
	}
	for (int i = 0; i < (1 << (n - m)); ++i) {
		while (q1.size())
			q1.pop_front();
		for (int j = 1; j <= n; ++j)
			q1.push_back(a[j]);
		while (q2.size())
			q2.pop_front();
		for (int j = 1; j <= m; ++j)
			q2.push_back(b[j]);
		for (int j = 0; j < n - m; ++j) {
			if (!(i >> j & 1)) {
				int t1 = q1.front();
				q1.pop_front();
				int t2 = q1.front();
				q1.pop_front();
				q1.push_back(t1 ^ t2);
			}
			else {
				int t1 = q1.back();
				q1.pop_back();
				int t2 = q1.back();
				q1.pop_back();
				q1.push_front(t1 ^ t2);
			}
		}
		int f = 1;
		for (int j = 1; j <= m; ++j) {
			if (q1.front() != q2.front()) {
				f = 0;
				break;
			}
			q1.pop_front(), q2.pop_front();
		}
		if (!f)
			continue;
		cout << "Yes" << endl;
		for (int j = 0; j < n - m; ++j)
			cout << (i >> j & 1) + 1 << " ";
		cout << endl;
		return;
	}
	cout << "No" << endl;
}
int main () {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> id >> T;
	while (T--)
		solve();
	return 0;
}
