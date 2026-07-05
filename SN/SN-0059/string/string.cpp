// SN-0059
//#define _GLIBCXX_DEBUG
#include <bits/stdc++.h>

// impossible

using namespace std;
int c, T;

void solve() {
	int n, k;
	cin >> n >> k;

	basic_string<char> s;
	cin >> s;

	if (n <= 15) {
		int v = 0;
		for (char ch : s) {
			v = (v << 1) + (ch - '0');
		}
//		cout << "v: " << v << "\n";

		for (int ans = n; ans <= 15; ++ans) {
//			cout << "ans: " << ans << '\n';
			for (int t = 0; t < (1 << ans); ++t) {
				bool flag = false;
				for (int i = 0; i <= ans - n; ++i) {
					if (((t >> i) & ((1 << n) - 1)) == v) {
						flag = true;
						break;
					}
				}

				if (flag) {
					int cnt = 0;
//					cout << "rev: " << t << "\n";

					for (int i = 0; i < ans; ++i) {
						for (int j = 1; j <= ans - i; ++j) {
							int x = (t >> i) & ((1 << j) - 1), tmp = v;

							if (j < n) {
								x <<= n - j;
							} else if (j > n) {
								tmp <<= j - n;
							}

//							cout << i << " " << j << " " << x << " " << tmp << "\n";

							if (x < tmp || (x == tmp && j < n)) {
								cnt++;
							}
						}
					}

					if (cnt == k) {
						for (int i = ans - 1; i >= 0; --i) {
							cout << ((t >> i) & 1);
						}
						cout << '\n';
						return;
					}
				}
			}
		}
		cout << "Impossible\n";
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> c >> T;
	for (int _ = 0; _ < T; ++_) {
		solve();
	}
	return 0;
}
