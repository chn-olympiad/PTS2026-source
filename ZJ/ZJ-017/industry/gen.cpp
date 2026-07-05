#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

int c, n = 2000, m = 2000;

mt19937_64 rnd(chrono::steady_clock().now().time_since_epoch().count());

int main() {
	assert(freopen("industry.in", "w", stdout));
	cout << c << "\n" << n << "\n";
	for (int i = 2; i <= n; ++i) {
		cout << i << " " << rnd() % (i - 1) + 1 << "\n";
	}
	cout << m << "\n";
	while (m--) {
		cout << rnd() % n + 1 << " " << rnd() % n + 1 << " 0 0 " << rnd() % n + 1 << "\n";
	}
	return 0;
}
