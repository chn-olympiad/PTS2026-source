#include <bits/stdc++.h>
using namespace std;

long long read() {
	long long x = 0, k = 1; char c = getchar();
	while (c != '-' && (c < '0' || c > '9')) c = getchar();
	if (c == '-') k = -1, c = getchar();
	while (c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48), c = getchar();
	return x * k;
}

const int N = 507;

int n, m;
int a[N], b[N], na[N], nb[N], sum[N];
int f[N][N], pre[N][N]; int delta;

void deal(int num) {
	int x = 0, y = num;
	while (x + y > 1) {
		if (y >= 2) {
			y -= 2, x ++;
			cout << 1 << ' ';
		} else {
			x -= 2, y ++;
			cout << 2 << ' ';
		}
	}
}

void output(int i, int j) {
	if (!i && !j) return ;
	output(i - pre[i][j], j - 1);
	deal(pre[i][j]);
}

void solve() {
	n = read(), m = read();
	for (int i = 1; i <= n; i ++) a[i] = read();
	for (int i = 1; i <= m; i ++) b[i] = read();
	if (n <= 16 && m <= 16) {
		bool F = 0;
		for (int s = 0; s < (1 << (n - m)); s ++) {
			deque<int> q;
			for (int i = 1; i <= n; i ++)
				q.push_back(a[i]);
			for (int i = 0; i < n - m; i ++) {
				if (((s >> i) & 1)) {
					int x = q.back(); q.pop_back();
					int y = q.back(); q.pop_back();
					q.push_front((x ^ y));
				} else {
					int x = q.front(); q.pop_front();
					int y = q.front(); q.pop_front();
					q.push_back((x ^ y));
				}
			} 
			bool flg = 1;
			for (int i = 1; i <= m; i ++) {
				if (q.front() != b[i]) {
					flg = 0;
				}
				q.pop_front();
			}
			if (flg) {
				cout << "Yes\n";
				F = 1;
				for (int j = 0; j < n - m; j ++) {
					if ((s >> j) & 1) {
						cout << "2 ";
					} else {
						cout << "1 ";
					}
				}
				cout << "\n";
				break;
			}
		}
		if (!F) {
			cout << "No\n";
		}
	} else if (c == 5 && c == 6) {
		if (n % 3 == 0) {
			cout << "No\n";
		}
	} else {
		for (int i = 1; i <= n; i ++) na[i] = a[i];
		for (int i = 1; i <= m; i ++) nb[i] = b[i];
		for (int i = 1; i <= n; i ++) sum[i] = (sum[i - 1] ^ na[i]);
		for (int i = 0; i <= n; i ++) {
			for (int j = 0; j <= n; j ++)
				f[i][j] = 0, pre[i][j] = 0;
		}
		f[0][0] = 1;
		for (int i = 1; i <= n; i ++) {
			for (int j = 1; j <= m; j ++) {
				for (int len = 1; len <= i; len ++) {
					if (f[i - len][j - 1] && (sum[i] ^ sum[i - len]) == nb[j] && (len % 3 == 1)) {
						f[i][j] = 1, pre[i][j] = len;
						break; 
					}
				}
			}
		}
		if (!f[n][m]) {
			cout << "No\n";
		} else {
			cout << "Yes\n";
			output(n, m);
			cout << '\n';
		}
	}
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t = 1;
	c = read(), t = read();
	while (t --)
		solve();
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
50 5
1 1 1 153679050 389491256 614762126 330646372 1069961504 145615012 284563638 537707342 38514896 107974554 934701792 450187312 188086376 299817464 1068186386 566779234 1026026190 480258186 802551444 937773636 213834788 449377204 330834010 27558012 614488584 996557804 870689654 234553156 363551418 591437136 401676814 461486792 889464658 399797568 726015708 358002328 1061981638 433799254 379250486 959962772 712979366 112572864 422918006 660589512 728724470 372607314 205507758
1 1 1 55589662 278959470
*/
