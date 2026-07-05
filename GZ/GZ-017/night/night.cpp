// GZ-017 林钰涵 贵阳市第一实验中学
#include <bits/stdc++.h>
using namespace std;

int testid;

int n, m, a[255], b[255], p[255];

void solve() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= m; i++) {
		cin >> b[i];
	}
	if (testid == 3) {
		int s = 0;
		for (int i = 1; i <= n; i++) {
			s ^= a[i];
		}
		if (s == b[1]) {
			cout << "Yes\n";
			for (int i = 1; i < n; i++) {
				cout << "1 ";
			}
			cout << '\n';
		} else cout << "No\n";
		return ;
	}
	if (n <= 16) {
		deque<int> q;
		for (int S = 0; S < 1 << (n - m); S++) {
			while (!q.empty()) q.pop_front();
			for (int i = 1; i <= n; i++) {
				q.push_back(a[i]);
			}
			for (int i = 0; i < n - m; i++) {
				if (S & (1 << i)) {
					int u = q.front();
					q.pop_front();
					int v = q.front();
					q.pop_front();
					q.push_back(u ^ v);
				} else {
					int u = q.back();
					q.pop_back();
					int v = q.back();
					q.pop_back();
					q.push_front(u ^ v);
				}
			}
			bool ok = true;
			for (int i = 1; i <= m && ok; i++) {
				int u = q.front();
				q.pop_front();
				if (u != b[i]) ok = false;
			}
			if (ok) {
				cout << "Yes\n";
				for (int i = 0; i < n - m; i++) {
					if (S & (1 << i)) cout << '1';
					else cout << '2';
					cout << ' ';
				}
				cout << '\n';
				return ;
			}
		}
	}
	cout << "No\n";
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int _;
    for (cin >> testid >> _; _; --_) {
    	solve();
	}
    return 0;
}
