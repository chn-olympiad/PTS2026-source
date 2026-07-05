#include <bits/stdc++.h>

using namespace std;

const int N = 260;

int n, m, a[N], b[N]; 

namespace BF {
	void mian() {
		cin >> n >> m;
		for (int i = 1; i <= n; ++ i ) cin >> a[i];
		for (int i = 1; i <= m; ++ i ) cin >> b[i];
		for (int s = 0; s < 1 << n - m; ++ s ) {
			deque<int> q;
			for (int i = 1; i <= n; ++ i ) q.push_back(a[i]);
			for (int j = 0; j < n - m; ++ j )
				if (s >> j & 1) {
					int u = q.back();
					q.pop_back();
					int v = q.back();
					q.pop_back();
					q.push_front(u ^ v);
				} else {
					int u = q.front();
					q.pop_front();
					int v = q.front();
					q.pop_front();
					q.push_back(u ^ v);
				}
			bool flg = true;
			for (int i = 0; i < m; ++ i ) flg &= q[i] == b[i + 1];
			if (flg) {
				cout << "Yes\n";
				for (int i = 0; i < n - m; ++ i ) cout << (s >> i & 1) + 1 << ' ';
				cout << '\n';
				return;
			}
		}
		cout << "No\n";
	}
}

namespace M1 {
	void mian() {
		int sum = 0;
		cin >> n >> m;
		for (int i = 1; i <= n; ++ i ) {
			cin >> a[i];
			sum ^= a[i];
		}
		for (int i = 1; i <= m; ++ i ) {
			cin >> b[i];
		}
		if (sum == b[1]) {
			cout << "Yes\n";
			for (int i = 1; i < n; ++ i ) cout << 1 << ' ';
			cout << '\n';
		} else {
			cout << "No\n";
		}
	}
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int _, T;
	cin >> _ >> T;
	while (T -- ) {
		if (_ <= 2) BF::mian();
		else M1::mian();
	}
	return 0;
}
