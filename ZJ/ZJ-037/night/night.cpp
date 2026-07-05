#include <bits/stdc++.h>
using namespace std;

int a[505], b[255], c[255], s[255];
int f[255][255][2][3], g[255][255][2][3];

void upd(int j, int k, int e, int t, int op) {
	if (op == 0) {
		for (int x = 0; x < 3; x ++ ) {
			int y = x;
			if (x == 1) y = 2;
			if (t % 3 == 1) {
				f[k][e][0][y] |= f[j][e - 1][0][x];
				g[k][e][1][y] |= g[j][e - 1][1][x] | g[j][e - 1][0][x];
			}
			else if (t % 3 == 2) {
				f[k][e][1][y] |= f[j][e - 1][1][x] | f[j][e - 1][0][x];
				g[k][e][0][y] |= g[j][e - 1][0][x];
			}
		}
	} else if (op == 1) {
		for (int x = 0; x < 2; x ++ ) {
			int y = 1;
			if (t % 3 == 1) {
				f[k][e][0][y] |= f[j][e - 1][0][x];
				g[k][e][1][y] |= g[j][e - 1][1][x] | g[j][e - 1][0][x];
			}
			else if (t % 3 == 2) {
				f[k][e][1][y] |= f[j][e - 1][1][x] | f[j][e - 1][0][x];
				g[k][e][0][y] |= g[j][e - 1][0][x];
			}
		}		
	} else {
		for (int x = 0; x < 2; x ++ ) {
			int y = 2;
			if (t % 3 == 1) {
				f[k][e][0][y] |= f[j][e - 1][0][x];
				g[k][e][1][y] |= g[j][e - 1][1][x] | g[j][e - 1][0][x];
			}
			else if (t % 3 == 2) {
				f[k][e][1][y] |= f[j][e - 1][1][x] | f[j][e - 1][0][x];
				g[k][e][0][y] |= g[j][e - 1][0][x];
			}
		}				
	}
}

void solve() {
	memset(f, 0, sizeof f);
	memset(g, 0, sizeof g);
	int n, m;
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i ++ ) {
		scanf("%d", &a[i]);
		a[n + i] = a[i];
	}
	int ok = 1;
	for (int i = 1; i <= m; i ++ )
		scanf("%d", &b[i]), ok &= (a[i] == b[i]);
	if (n == m && ok) {
		puts("Yes");
		puts("");
		return;
	}
	for (int i = 1; i <= n; i ++ ) {
		for (int j = 0; j < n; j ++ ) {
			c[j + 1] = a[i + j];
			s[j + 1] = s[j] ^ c[j + 1];
		}
		int l = n - i + 1;
		f[0][0][0][0] = g[0][0][0][0] = 1;
		for (int j = 0; j < n; j ++ )
			for (int e = 1; e <= m; e ++ )
				for (int k = j + 1; k <= n; k ++ ) {
					if ((s[k] ^ s[j]) != b[e]) continue;
					if (k == j + 1) {
						int t = k - j;
						if (k != l) upd(j, k, e, t, 1);
						else upd(j, k, e, t, 2);
					} else {
						if (j < l && k > l) {
							int t = l - j + k - j + k - j;
							upd(j, k, e, t, 0);
							t = l - j + l - j + k - j;
							upd(j, k, e, t, 0);
						} else {
							int t = k - j;
							upd(j, k, e, t, 0);
						}
					}
				}
		int flg = 0;
		for (int i = 0; i < 2; i ++ )
			for (int j = 0; j < 3; j ++ )
				if (f[n][m][i][j])
					flg = 1;
		if (flg) {
			puts("Yes");
			for (int p = 1; p <= n - m; p ++ ) printf("1 ");
			puts("");
			return;
		}
	}
	puts("No");
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, T;
	scanf("%d%d", &c, &T);
	while (T -- ) {
		solve();
	}
	return 0;
}
