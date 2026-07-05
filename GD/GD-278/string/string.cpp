#include <bits/stdc++.h>
#define int long long
using namespace std;

int c, t, n, k, a[20];
char s[1010], ans[1010];
signed main() {
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	scanf ("%lld%lld", &c, &t);
	while (t--) {
		scanf ("%lld%lld%s", &n, &k, s + 1);
		if (c >= 1 && c <= 3) { // A
			int vis = 0;
			for (int len = 1; len <= 15; len++)
				if (!vis) {
					for (int mask = 0; mask < (1 << len); mask++) {
						for (int i = 1; i <= len; i++)
							if (mask & (1 << i - 1))
								a[i] = 1;
							else
								a[i] = 0;
						int flag = 0, cnt = 0;
						for (int i = 1; i <= len + 1 - n; i++) {
							int f = 1;
							for (int j = 0; j < n; j++)
								f &= a[i + j] == s[j + 1] - '0';
							flag |= f;
						}
						for (int i = 1; i <= len; i++)
							for (int j = i; j <= len; j++) {
								int f = -1;
								for (int k = 0; k < min (j - i + 1, n); k++)
									if (a[i + k] != s[k + 1] - '0') {
										f = a[i + k] < s[k + 1] - '0';
										break;
									}
								if (f == -1)
									f = j - i + 1 < n;
								cnt += f;
							}
						if (flag && cnt == k) {
							vis = 1;
							for (int i = 1; i <= len; i++)
								ans[i] = a[i] + '0';
							ans[len + 1] = '\0';
							break;
						}
					}
				}
			if (vis) {
				printf ("%s\n", ans + 1);
				continue;
			} else
				printf ("Impossible\n");
		} else if (c >= 4 && c <= 6) {
		}
	}
	return 0;
}



