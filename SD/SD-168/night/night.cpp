#include <bits/stdc++.h>
using namespace std;
int p[800];
bool flag = 0;
int n, m, ans[260], a[260], b[260];
void check() {
	int l, r;
	l = 250;
	r = l + n - 1;
	for (int i = 1; i <= n; i++) {
		p[i + l - 1] = a[i];
	}
	for (int i = 1; i <= n - m; i++) {
		if (ans[i] == 1) {
			p[++r] = p[l] ^ p[l + 1];
			l += 2; 
		} else {
			p[--l] = p[r] ^ p[r - 1];
			r -= 2;
		}
	}
	for (int i = l; i <= r; i++) {
		if (p[i] != b[i - l + 1]) {
			return;
		}
	}
	flag = 1;
	cout << "YES" << endl;
	for (int i = 1; i <= n - m; i++) {
		cout << ans[i] << ' ';
	}
	cout << endl;
}
void dfs(int k) {
	if (flag) return;
	if (k > n - m) {
		check();
		return;
	}
	for (int i = 1; i <= 2; i++) {
		ans[k] = i;
		dfs(k + 1);
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
		}
		for (int i = 1; i <= m; i++) {
			cin >> b[i];
		}
		if (c <= 2) {
			flag = 0;
			dfs(1);
			if (!flag) {
				cout << "NO" << endl;
			}
		} else if (c == 3) {
			for (int i = 2; i <= n; i++) {
				a[1] ^= a[i];
			}
			if (a[1] == b[1]) {
				cout << "YES\n";
				for (int i = 1; i <= n - m; i++) {
					cout << 1 << ' ';
				}
				cout << endl;
			} else {
				cout << "NO" << endl;
			}
		} else {
			for (int i = 1; i <= n; i++) {
				a[i] ^= a[i - 1];
			}
			flag = 0;
			for (int j = 1; j <= n; j++) {
				for (int k = j + 1; k <= n; k++) {
					int tmp = a[k - 1] ^ a[j], ptmp = a[n] ^ tmp;
					int p = j % 3, q = (n - k + 1) % 3, ttt;
					if (p == 2 && q == 1 || p == 0 && q == 2 || p == 1 && q == 0) {
						ttt = 1;
					} 
					if (p == 1 && q == 2 || p == 2 && q == 0 || p == 0 && q == 1) {
						ttt = 2;
					}
					if ((k - j + 1) % 3 == 2) ttt = 3 - ttt;
					if ((k - j + 1) % 3 == 0) continue; 
					if (b[3 - ttt] == tmp && b[ttt] == ptmp) {
							cout << "YES\n" << endl;
							flag = 1;
							break;
						}
					if (flag) break;
				}
			}
			if (flag == 0) {
				cout << "NO" << endl;
			}
		}
	}
	return 0;
}
