#include<bits/stdc++.h>
using namespace std;
int c, t, n, m, a[255], b[255];
int ans[255];
deque<int> q;
bool flag = 0;
void dfs(int x) {
	if (flag) return;
	if (x > n - m) {
		q.clear();
		for (int i = 1; i <= n; i++) q.push_back(a[i]);
		for (int i = 1, x, y; i <= n - m; i++) {
			if (ans[i] == 1) {
				x = q.front();
				q.pop_front();
				y = q.front();
				q.pop_front();
				q.push_back(x ^ y);
			}
			else {
				x = q.back();
				q.pop_back();
				y = q.back();
				q.pop_back();
				q.push_front(x ^ y);
			}
		}
		for (int i = 1; i <= m; i++) {
			if (q.front() != b[i]) return;
			q.pop_front();
		}
		cout << "Yes\n";
		flag = 1;
		for (int i = 1; i <= n - m; i++) cout << ans[i] << " ";
		cout << "\n";
		return;
	}
	ans[x] = 1;
	dfs(x + 1);
	ans[x] = 2;
	dfs(x + 1);
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while (t--) {
		cin >> n >> m;
		flag = 0;
		q.clear();
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
		}
		for (int i = 1; i <= m; i++)
			cin >> b[i];
		if (m == 1) {
			int x = 0;
			for (int i = 1; i <= n; i++) x ^= a[i];
			if (x == b[1]) {
				cout << "Yes\n";
				for (int i = 1; i <= n - m; i++) cout << "1 ";
				cout << "\n";
			}
			else cout << "No\n";
			continue;
		}
		dfs(1);
		if (flag == 0) cout << "No\n";
//		cout  << "\nnext\n";
	}
	return 0;
}