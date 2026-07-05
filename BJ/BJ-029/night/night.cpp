#include <bits/stdc++.h>
using namespace std;

const int N = 255;

int subid, T, n, m, a[N], b[N], oa[N], na[N];

void work(int cid) {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= m; i++) {
		cin >> b[i];
	}
	if (m == 1) {
		int s = 0;
		for (int i = 1; i <= n; i++) {
			s ^= a[i];
		}
		if (s == b[1]) {
			cout << "Yes\n";
			for (int i = 1; i < n; i++) {
				cout << 1 << ' ';
			}
			cout << '\n';
		} else {
			cout << "No\n";
		}
		return;
	}
	if (n <= 16) {
		for (int s = 0; s < 1 << n - m; s++) {
			for (int i = 1; i <= n; i++) {
				oa[i] = a[i];
			}
			int cnt = n;
			for (int x = 0; x < n - m; x++) {
				int c = s >> x & 1;
				if (!c) {
					for (int i = 3; i <= cnt; i++) {
						na[i - 2] = oa[i];
					}
					na[cnt - 1] = oa[1] ^ oa[2];
					cnt--;
				} else {
					for (int i = 1; i <= cnt - 2; i++) {
						na[i + 1] = oa[i];
					}
					na[1] = oa[cnt - 1] ^ oa[cnt];
					cnt--;
				}
				for (int i = 1; i <= cnt; i++) {
					oa[i] = na[i];
				}
			}
			bool ok = 1;
			for (int i = 1; i <= cnt; i++) {
				ok &= oa[i] == b[i];
			}
			if (ok) {
				cout << "Yes\n";
				for (int x = 0; x < n - m; x++) {
					cout << (s >> x & 1) + 1 << ' ';
				}
				cout << '\n';
				return;
			}
		}
		cout << "No\n";
		return;
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> subid >> T;
	for (int cid = 1; cid <= T; cid++) {
		work(cid);
	}

	return 0;
}