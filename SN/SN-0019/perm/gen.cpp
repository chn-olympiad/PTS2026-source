#include <bits/stdc++.h>
using namespace std;
int n = 500, a[100005];
mt19937_64 mt{(unsigned long long) random_device{}()};

signed main() {
	freopen("sample.in", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int k = n - 2;
	int i;
	for (i = 0; i < n; i++) {
		if (k < 0) break;
		a[i] = k;
		k -= 2;
	}
	k = 1;
	for (; i < n; i++) {
		a[i] = k;
		k += 2;
	}
	cout << 0 << ' ' << 1 << '\n';
	cout << n << '\n';

	for (int i = 0; i < n; i++) cout << a[i] << ' ';
	return 0;
}

/*
5 4 1 2 0 6 8 3 9 7
*/
