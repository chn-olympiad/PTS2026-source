#include <bits/stdc++.h>
#define For(i, a, b) for (int i = (a); i <= (b); i ++)
#define foR(i, a, b) for (int i = (a); i >= (b); i --)
#define int long long
using namespace std;
int c, t, cnt;
char s[205];
int n, k, a[205], b[205];
int ar[65540][16];
int len[65540];
void dfs (int x) {
	if (x != 1) {
		++ cnt;
		For (i, 1, x - 1) ar[cnt][i] = b[i];
		len[cnt] = x - 1;
	}
	if (x == 16) return;
	b[x] = 0;
	dfs (x + 1);
	b[x] = 1;
	dfs (x + 1);
}
int f[51][2005];
//cur 0, duoshao ge 
int dp (int cur, int rst) {
	if (rst < 0) return 1000000000;
	if (rst == 0) return 0;
	if (f[cur][rst]) return f[cur][rst];
	return f[cur][rst] = min (dp (min (n, cur + 1), rst - min (cur + 1, n - 1) ) + 1, dp (1, rst - 1) + 2);
}
signed main () {
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	cin >> c >> t;
	if (c >= 1 && c <= 3) dfs (1);
	while (t --) {
		cin >> n >> k;
		scanf ("%s", s + 1);
		For (i, 1, n) a[i] = s[i] - 48;
		if (c >= 1 && c <= 3) {
			int ans = -1;
			For (i, 1, cnt) {
				int ll = len[i];
				if (len[i] <= n) continue;
				bool f = 0;
				For (j, 1, ll - n + 1) {
					bool ff = 0;
					For (k, 1, n) {
						if (a[k] != ar[i][j + k - 1]) { ff = 1;break;}
					}
					if (!ff) f = 1;
				}
				if (!f) continue;
				int cccnt = 0;
				For (j, 1, ll) {
					For (k, j, ll) {
						int xx = min (k - j + 1, n);
						int f = 0;
						For (l, 1, xx) {
							if (ar[i][j + l - 1] < a[l]) {
								f = 1;
								break;
							} else if (ar[i][j + l - 1] > a[l]) {
								f = -1;
								break;
							}
						}
						if (f == 1 || (k - j + 1 < n && f == 0) ) ++ cccnt;
					}
				}
				if (cccnt == k) if (ans == -1 || len[ans] > len[i]) ans = i;
			}
			if (ans == -1) cout << "Impossible" << '\n';
			else {
				For (i, 1, len[ans]) cout << ar[ans][i];
				cout << '\n';
			}
		} else if (c >= 4 && c <= 6) {
			For (i, 1, n) {
				For (j, 1, 2000) f[i][j] = 0;
			}
			if (n * (n + 1) / 2 - 1 > k) {
				cout << "Impossible" << '\n';
				continue;
			}
			int cur = n;
			k -= n * (n + 1) / 2 - 1;
			For (i, 1, n) cout << 0;
			while (k) {
				if (dp (min (n, cur + 1), k - min (cur + 1, n - 1) ) + 1 < dp (1, k - 1) + 2) {
					cout << 0;
					k -= min (cur + 1, n - 1);
					++ cur;
				} else {
					cout << 10;
					-- k;
					cur = 1;
				}
			}
			cout << '\n';
		} else {
			
		}
	}
	return 0;
}
