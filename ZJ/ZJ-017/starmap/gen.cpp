#include <bits/stdc++.h>
using namespace std;

int c = 0, T = 100;

mt19937_64 rnd(chrono::steady_clock().now().time_since_epoch().count());

int main() {
	assert(freopen("starmap.in", "w", stdout));
	// T = 1;
	T = 10;
	cout << c << " " << T << "\n";
	while (T--) {
		int n = rnd() % 5 + 4;
		// int n = 8;
		int k = rnd() % (n - 3) + 2;
		n = 8, k = 4;
		int p = 500;
		vector<pair<int, int>> s;
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (rnd() & 1) {
					s.emplace_back(i, j);
				}
			}
		}
		cout << n << " " << s.size() << " " << k << " " << p << "\n";
		for (auto [u, v]: s) {
			cout << u << " " << v << "\n";
		}
	}
	return 0;
}
