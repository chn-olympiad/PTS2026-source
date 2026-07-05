#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 1e6 + 5;

int c, T, n, m, a[N], b[N];

signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios :: sync_with_stdio(0), cin.tie(0), cout.tie(0);
	
	cin >> c >> T;
	
	while (T -- ) {
		cin >> n >> m;
		for (int i = 1; i <= n; ++ i ) cin >> a[i];
		for (int i = 1; i <= m; ++ i ) cin >> b[i];
		if (m == 1) {
			int res = 0;
			for (int i = 1; i <= n; ++ i ) res ^= a[i];
			if (res == b[1]) {
				cout << "Yes" << '\n';
				for (int i = 1; i < n; ++ i ) cout << 1 << ' ';
				cout << '\n';
			} else {
				cout << "No" << '\n';
			}
			continue;
		}
		bool is = false;
		for (int t = 0; t < (1 << (n - m)); ++ t ) {
			deque <int> q;
			for (int i = 1; i <= n; ++ i ) q.push_back(a[i]);
			for (int i = 1; i <= n - m; ++ i ) {
				if (t >> (i - 1) & 1) {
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
			}
			bool ok = true;
			for (int i = 1; i <= m; ++ i ) ok &= b[i] == q[i - 1];
			if (ok) {
				is = true;
				cout << "Yes" << '\n';
				for (int i = 1; i <= n - m; ++ i ) cout << (t >> (i - 1) & 1) + 1 << ' ';
				cout << '\n';
				break;
			} 
		}
		if (!is) cout << "No" << '\n';
	}
	
	return 0;
}
