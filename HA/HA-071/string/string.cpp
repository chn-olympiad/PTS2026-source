#include <bits/stdc++.h>
#include <unistd.h>
using namespace std;

const int K = 3000;

int n, k;
string s;

bool cmp(int a, int la, int b, int lb)
{
	for (int i = 0; i < la && i < lb; i++) {
		int x1 = a & (1 << i), x2 = b & (1 << i);
		if (x1 != x2) return x1 < x2;
	}
	return la < lb;
}

int f[K+5], last[K+5];

inline int worth(int len)
{
	return len < n ? len * (len + 1) / 2 : n * (n - 1) / 2 + (n - 1) * (len - n + 1);
}

bool val[K+5][K+5];
pair<int, int> pre[K+5][K+5];

inline int prize(int one, int zero, int pos)
{
	if (one < n) return (2 * pos + zero + one - 1) * (zero + one) / 2;
	else return (2 * pos + zero + n - 1) * (zero + n - 1) / 2 + (one - n + 1) * (n - 1);
}

int main(void)
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	int cid, test;
	scanf("%d %d", &cid, &test);
	while (test--) {
		cin >> n >> k >> s;
		if (1 <= cid && cid <= 3) {
			int bin = 0;
			for (int i = 0; i < s.size(); i++) {
				if (s[i] == '1')
					bin |= 1 << i;
			}

			bool finish = 0;
			int ans, ansl;
			for (int len = s.size(); len <= 15 && !finish; len++) {
				for (int i = 0; i < (1 << len); i++) {
					int cnt = 0;
					bool flag = 0;
					for (int j = 0; j < len; j++) {
						int tmp = 0;
						for (int k = j; k < len; k++) {
							if (i & (1 << k)) tmp |= 1 << (k - j);
							if (k - j + 1 == s.size() && tmp == bin) flag = 1;
							if (cmp(tmp, k - j + 1, bin, s.size())) cnt++;
						}
					}
					if (cnt == k && flag) {
						ans = i; ansl = len;
						finish = 1;
						break;
					}
				}
			}
			if (finish) for (int i = 0; i < ansl; i++) printf("%d", (ans >> i) & 1);
			else printf("Impossible");
			puts("");
		} else if (4 <= cid && cid <= 6) {
			int ans = n * (n - 1) / 2 + (n - 1);
			if (k < ans) {
				puts("Impossible");
				continue;
			}

			f[0] = 0;
			for (int i = 1; i <= k - ans; i++) {
				f[i] = 0x3fffffff;
				for (int j = 1; worth(j) <= i; j++) {
					int p = worth(j);
					if (f[i - p] + j + 1 < f[i]) {
						f[i] = f[i - p] + j + 1;
						last[i] = j;
					}
				}
			}

			int minans = 0x3fffffff, minp = 0;
			for (int i = 0; worth(n + i) <= k; i++) {
				int p = worth(n + i);
				if (n + i + f[k - p] < minans) {
					minans = n + i + f[k - p];
					minp = n + i;
				}
			}

			for (int i = 1; i <= minp; i++) putchar('0');

			for (int x = k - worth(minp); x; x -= worth(last[x])) {
				putchar('1');
				for (int i = 1; i <= last[x]; i++) putchar('0');
			}
			puts("");
		} else if (7 <= cid && cid <= 9) {
			int ans = prize(n, 0, 1);
			val[n][ans] = 1;

			if (ans > k) {
				puts("Impossible");
				continue;
			}

			int i;
			for (i = n + 1; i <= 3000 && !val[i - 1][k]; i++) {
				for (int j = ans; j <= k; j++) {
					val[i][j] = 0;
					pre[i][j] = {};

					for (int one = 0; one <= i - n && !val[i][j]; one++) {
						if (i == one + n && prize(one + n, 0, 1) == j) {
							val[i][j] = 1;
							pre[i][j] = make_pair(one, 0);
						}
						for (int zero = 1; zero + one <= i - n && !val[i][j]; zero++) {
							int p = j - prize(one, zero, i - one - zero + 1);
							if (j < prize(one, zero, i - one - zero + 1)) continue;
							if (val[i - one - zero][p]) {
								val[i][j] = 1;
								pre[i][j] = make_pair(one, zero);
								break;
							}
						}
					}
				}
			}

			if (val[i - 1][k]) {
				int pos = i - 1, tot = k;
				while (pos != n && tot != ans) {
	//				printf("pos=%d tot=%d\n", pos, tot);
					int o = pre[pos][tot].first, z = pre[pos][tot].second;
					for (int i = 1; i <= o; i++) putchar('1');
					for (int i = 1; i <= z; i++) putchar('0');
					pos -= o + z;
					tot -= prize(o, z, pos + 1);

				}
				for (int i = 1; i <= n; i++) putchar('1');
				puts("");
			} else puts("Impossible");
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}


	//		int len = n - 1;
	//		while (k) {
	//			if (k - len < 0) {
	//				t += '1';
	//				len = 0;
	//			} else {
	//				k -= len;
	//				t += '0';
	//			}
	//			len++;
	//			len = min(len, n - 1);
	//		}
	//		reverse(t.begin(), t.end());
	//		cout << t << '\n';
