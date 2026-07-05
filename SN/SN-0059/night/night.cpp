// SN-0059
#include <bits/stdc++.h>

using namespace std;
int c, T;

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> c >> T;
	for (int _ = 0; _ < T; ++_) {
		int n, m;
		cin >> n >> m;

		vector<int> a(n + 2), b(m + 2);
		for (int i = 1; i <= n; ++i) {
			cin >> a[i];
		}

		for (int i = 1; i <= m; ++i) {
			cin >> b[i];
		}

		if (n == m) {
			cout << "Yes\n\n";
		} else if (m == 1) {
			int x = 0;
			for (int i = 1; i <= n; ++i) {
				x ^= a[i];
			}

			if (x == b[1]) {
				cout << "Yes\n";
				for (int i = 0; i < n - m; ++i) {
					cout << "1 ";
				}
				cout << "\n";
			} else {
				cout << "No\n";
			}
		} else if (n <= 16) {
			for (int i = 0; i < 1 << (n - m); ++i) {
				deque<int> tmp;
				for (int j = 1; j <= n; ++j) {
					tmp.push_back(a[j]);
				}

				for (int j = 0; j < n - m; ++j) {
					if ((i >> j) & 1) {
						int v1 = tmp.front();
						tmp.pop_front();
						int v2 = tmp.front();
						tmp.pop_front();
						tmp.push_back(v1 ^ v2);
					} else {
						int v1 = tmp.back();
						tmp.pop_back();
						int v2 = tmp.back();
						tmp.pop_back();
						tmp.push_front(v1 ^ v2);
					}
				}

				bool flag = true;
				for (int j = 0; j < m; ++j) {
					if (tmp[j] != b[j + 1]) {
						flag = false;
						break;
					}
				}

				if (flag) {
					cout << "Yes\n";
					for (int j = 0; j < n - m; ++j) {
						if ((i >> j) & 1) {
							cout << "1 ";
						} else {
							cout << "2 ";
						}
					}
					cout << "\n";

					goto end;
				}
			}

			cout << "No\n";

end:
			;
		}
	}
	return 0;
}
