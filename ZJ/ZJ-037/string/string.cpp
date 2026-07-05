#include <bits/stdc++.h>
using namespace std;

char s[205];
int f[3005], fr[3005];

void dfs(int k, string &ss) {
	if (k == 0) return;
	ss += "1";
	for (int i = 1; i <= fr[k]; i ++ ) ss += "0";
	dfs(k - fr[k] * (fr[k] + 1) / 2, ss);
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	scanf("%d%d", &c, &T);
	while (T -- ) {
		int n, k;
		scanf("%d%d", &n, &k);
		scanf("%s", s + 1);
		string str = "";
		for (int i = 1; i <= n; i ++ ) str += s[i];
		if (c <= 3) {
			int ok = 0;
			for (int i = n; i <= 15; i ++ ) {
				for (int j = 0; j < (1 << i); j ++ ) {
					int f = 0, t = 0;
					for (int l = 0; l < i; l ++ ) {
						string ss = "";
						for (int r = l; r < i; r ++ ) {
							if (j >> r & 1) ss += "1";
							else ss += "0";
							if (ss < str) t ++ ;
							else if (ss == str) f = 1;
						}
					}
					if (f && t == k) {
						for (int l = 0; l < i; l ++ )
							printf("%d", (j >> l & 1));
						puts("");
						ok = 1;
						break;
					}
				}
				if (ok) break;
			}
			if (!ok) puts("Impossible");
		} else if (c <= 6) {
			k -= n * (n + 1) / 2 - 1;
			if (k < 0) {
				puts("Impossible");
				continue;
			}
			string ss = "";
			for (int i = 1; i <= n; i ++ ) ss += "0";
			f[0] = 0;
			for (int i = 1; i <= 3000; i ++ ) {
				f[i] = 1e9, fr[i] = 0;
				for (int j = 1; j * (j + 1) / 2 <= i && j < n; j ++ ) {
					if (f[i - j * (j + 1) / 2] + j + 1 < f[i]) {
						f[i] = f[i - j * (j + 1) / 2] + j + 1;
						fr[i] = j;
					}
				}
			}
			int ans = 2e9, bst;
			for (int j = 0; j <= k / (n - 1); j ++ ) {
				if (n + j + f[k - (n - 1) * j] < ans) {
					ans = n + j + f[k - (n - 1) * j];
					bst = j;
				}
			}
			for (int i = 0; i < bst; i ++ ) ss += "0";
			k -= (n - 1) * bst;
			dfs(k, ss);
			cout << ss << endl;
		} else if (c <= 9) {
			int ans = 2e9, tx, ty;
			for (int x = 0; x <= k; x ++ )
				for (int y = 0; y <= k; y ++ ) {
					if (x * (x + 1) / 2 + x * n + n * (n + 1) / 2 - 1 + (n - 1) * y + y * (y + 1) / 2 + x * y == k) {
						if (x + y < ans) ans = x + y, tx = x, ty = y;
					}
				}
			if (ans == 2e9) {
				puts("Impossible");
				continue;
			}
			for (int i = 1; i <= tx; i ++ ) cout << "0";
			for (int i = 1; i <= n; i ++ ) cout << "1";
			for (int i = 1; i <= ty; i ++ ) cout << "0";
			cout << endl;
		}
	}
	return 0;
}
