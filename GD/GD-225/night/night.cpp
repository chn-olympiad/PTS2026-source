#include <bits/stdc++.h>
using namespace std;

const int N = 250;

int n, m;
int a[N + 10], b[N + 10];
int tmp[3 * N + 10];

void work() {
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	for (int i = 1; i <= m; ++i) cin >> b[i];
	if (n - m > 16) {
		cout << "No" << '\n';
	}
	if (n == m) {
		for (int i = 1; i <= n; ++i) {
			if (a[i] != b[i]) {
				cout << "No" << '\n'; return;
			}
		}
		cout << "Yes" << '\n' << '\n'; return;
	} 
	int len = n - m;
	for (int i = 0; i < (1 << len); ++i) {
		for (int j = 1; j <= n; ++j) tmp[j + n] = a[j];
		int l = n + 1, r = 2 * n;
		for (int j = 0; j < len; ++j) {
			if (i & (1 << j)) {
				tmp[++r] = tmp[l] ^ tmp[l + 1]; l += 2;
			}
			else {
				tmp[--l] = tmp[r] ^ tmp[r - 1]; r -= 2;
			}
		}
		int flag = 1;
		for (int j = 0; j < m && flag; ++j) {
			if (tmp[l + j] != b[j + 1]) flag = 0;
		}
		if (flag) {
			cout << "Yes" << '\n';
			for (int j = 0; j < len; ++j) {
				if (i & (1 << j)) cout << 1 << ' ';
				else cout << 2 << ' ';
			}
			cout << '\n'; return;
		}
	}
	cout << "No" << '\n';
}

int main() {
	freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int _c, T; cin >> _c >> T;
	while (T--) work(); 
	return 0;
}

/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

0 1
3 2
3 4 2
6 3
*/
