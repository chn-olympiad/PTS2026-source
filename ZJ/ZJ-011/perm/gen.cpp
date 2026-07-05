#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;

mt19937 rd(chrono::steady_clock().now().time_since_epoch().count());
mt19937_64 rdll(chrono::steady_clock().now().time_since_epoch().count());

ll rnd(ll l, ll r) {
	return (rdll() % (r - l + 1)) + l;
}

const int N = 3e4 + 5;
int a[N];

signed main() {
	assert(freopen("perm.in", "w", stdout));

	int c = 0, T = 10;
	cout << c << ' ' << T << '\n';
	while (T--) {
		int n = 10000;
		cout << n << '\n';
		int lt = 0, rt = n - 1;
		for (int i = n - 1; i >= 0; --i) {
			if (rd() & 1) {
				a[lt++] = i;
			}
			else {
				a[rt--] = i;
			}
		}
		for (int i = 0; i < n; ++i) {
			cout << a[i] << ' ';
		}
		cout << '\n';
	}

	return 0;
}
