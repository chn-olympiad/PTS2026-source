#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 255;

int c, t;
int n, m;
int a[N], b[N];

void solve() {
	cin >> n >> m;
	
	int xr = 0;
	for (int i = 1; i <= n; i ++)
		cin >> a[i], xr ^= a[i];
	for (int i = 1; i <= m; i ++)
		cin >> b[i];
	
	if (c == 3) {
		if (xr == b[1]) {
			cout << "Yes\n";
			for (int i = 1; i <= n - m; i ++)
				cout << 1 << ' ';
			cout << '\n';
			return;
		} else {
			cout << "No\n";
			return;
		}
	} else if (c <= 2) {
		for (int i = 0; i < 1 << n - m; i ++) {
			deque<int> q;
			for (int j = 1; j <= n; j ++)
				q.push_back(a[j]);
			for (int j = 0; j < n - m; j ++)
				if (i >> j & 1) {
					int x = q.back();
					q.pop_back();
					int y = q.back();
					q.pop_back();
					q.push_front(x ^ y);
				} else {
					int x = q.front();
					q.pop_front();
					int y = q.front();
					q.pop_front();
					q.push_back(x ^ y);
				}
			int ok = 1, pos = 1;
			while (q.size()) {
				ok &= q.front() == b[pos];
				pos ++, q.pop_front();
			}
			if (ok) {
				cout << "Yes\n";
				for (int j = 0; j < n - m; j ++)
					cout << 1 + (i >> j & 1) << ' ';
				cout << '\n';
				return;
			}
		}
		cout << "No\n";
	} else {
		cout << "No\n";
	}
}

int main() {
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	cin >> c >> t;
	
	while (t -- ) solve();

	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
