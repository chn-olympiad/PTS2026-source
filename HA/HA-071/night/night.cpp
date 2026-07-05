#include <bits/stdc++.h>
using namespace std;

const int N = 250;
int n, m, a[N+5], b[N+5];
int tmp[N+5];

int q[N+5], ft, rr;

int main(void)
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int cid, test;
	scanf("%d %d", &cid, &test);
	while (test--) {
		scanf("%d %d", &n, &m);
		for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
		for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
		if (m == 1) {
			if (n == 1 && a[1] == b[1]) puts("Yes\n");
			else puts("No");
			continue;
		}

		if (1 <= cid && cid <= 2) {
			bool good = 0;
			for (int i = 0; i <= (1 << n - m); i++) {
				ft = 50, rr = 49;
				for (int j = 1; j <= n; j++) q[++rr] = a[j];
				for (int b = 0; b < n - m; b++) {
					if (i & (1 << b)) {
						int x = q[rr--];
						int y = q[rr--];
						q[--ft] = x ^ y;
					} else {
						int x = q[ft++];
						int y = q[ft++];
						q[++rr] = x^y;
					}
				}

				bool flag = 1;
				for (int j = ft; j <= rr; j++)
					if (q[j] != b[j - ft + 1]) {
						flag = 0;
						break;
					}

				if (flag) {
					puts("Yes");
					for (int b = 0; b < n - m; b++) {
						if (i & (1 << b)) printf("2 ");
						else printf("1 ");
					}
					puts("");
					good = 1;
					break;
				}
			}
			if (!good) puts("No");
			continue;
		}

		if (m == 2) {
			bool flag = 0;
			for (int i = 1; i < n; i++) {
				if (a[i] == b[1] && a[i + 1] == b[2]) {
					flag = 1;
					puts("Yes");
					break;
				}
			}

			if (flag) {
				for (int i = 1; i <= n - m; i++) printf("1 ");
				puts("");
				continue;
			}

			int sum = 0;
			flag = 0;
			for (int i = 1; i <= n; i++) sum ^= a[i];
			for (int i = 1; i <= n; i++) if (b[1] == a[i] && b[2] == (sum^a[i]) || b[2] == a[i] && b[1] == (sum^a[i])) { flag = 1; break; }

			if (flag) {
				puts("Yes");
				for (int i = 1; i <= n - m; i++) printf("1 ");
				puts("");
				continue;
			}

			puts("No");
			continue;
		}
		
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}

