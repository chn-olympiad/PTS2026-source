#include <bits/stdc++.h>
using namespace std;
void solve1() {
	int n, m, x; cin >> n >> m;
	deque<int> a, b;
	for (int i = 1; i <= n; i++) 
		cin >> x, a.push_back(x);
	for (int i = 1; i <= m; i++)
		cin >> x, b.push_back(x);
	int len = n - m;
	for (int S = 0; S < (1 << len); S++) {
		deque<int> q = a;
		for (int i = 0; i < len; i++) {
			if ((S >> i) & 1) {
				int x1 = q.front(); q.pop_front();
				int x2 = q.front(); q.pop_front();
				q.push_back(x1 ^ x2);
			}
			else {
				int x1 = q.back(); q.pop_back();
				int x2 = q.back(); q.pop_back();
				q.push_front(x1 ^ x2);
			}
		}
		if (q != b) continue;
		cout << "Yes\n";
		for (int i = 0; i < len; i++) {
			if ((S >> i) & 1) cout << 1 << ' ';
			else cout << 2 << ' ';
		}
		cout << '\n';
		return;
	}
	cout << "No\n";
}
void solve2() {
	int n, m, sum = 0; cin >> n >> m;
	vector<int> a(n + 10), b(m + 10);
	for (int i = 1; i <= n; i++)
		cin >> a[i], sum ^= a[i];
	cin >> b[1];
	if (b[1] != sum) return cout << "No\n", void();
	cout << "Yes\n";
	for (int i = 1; i <= n - m; i++)
		cout << 1 << ' ';
	cout << '\n';
}
void solve3() {
	int n, m, sum1 = 0, sum2 = 0; cin >> n >> m;
	vector<int> a(n + 10), b(m + 10);
	for (int i = 1; i <= n; i++)
		cin >> a[i], sum1 ^= a[i];
	for (int i = 1; i <= m; i++)
		cin >> b[i], sum2 ^= b[i];
	if (sum1 != sum2) return cout << "No\n", void();
	cout << "Yes\n";
	for (int i = 1; i <= n - m; i++)
		cout << 1 << ' ';
	cout << '\n';
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T;
	if (c >= 1 && c <= 2) while (T--) solve1();
	else if (c == 3) while (T--) solve2();
	else while (T--) solve3();
	return 0;
}
