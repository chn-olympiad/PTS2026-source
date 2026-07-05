#include <bits/stdc++.h>
using namespace std;

int C, T, n, m, L, R, a[1005], b[255], c[25];

bool dfs(int u, int l, int r) {
	if (u == n - m + 1) {
		bool flg = true;
		for (int i = l; i <= r; i++) flg &= (a[i] == b[i - l + 1]);
		if (flg) {
			puts("Yes"); for (int i = 1; i < u; i++) printf("%d ", c[i]); return puts(""), true;
		}
		return false;
	}
	int d[50];
	for (int i = l; i <= r; i++) d[i] = a[i];
	c[u] = 1, a[r + 1] = a[l] ^ a[l + 1]; if (dfs(u + 1, l + 2, r + 1)) return true;
	for (int i = l; i <= r; i++) a[i] = d[i];
	c[u] = 2, a[l - 1] = a[r] ^ a[r - 1]; if (dfs(u + 1, l - 1, r - 2)) return true;
	for (int i = l; i <= r; i++) a[i] = d[i];
	return false;
}

void Sub1() {
	for (int i = 1; i <= n; i++) a[i + n] = a[i], a[i] = 0;
	L = n + 1, R = 2 * n;
	if (!dfs(1, L, R)) puts("No");
}
void Sub2() {
	int x = 0;
	for (int i = 1; i <= n; i++) x ^= a[i];
	if (x != b[1]) return puts("No"), void();
	puts("Yes");
	for (int i = 1; i < n; i++) printf("1 ");
	puts("");
}

//int op[255], f[255][255], pre[255][255];
//
//void Sub3() {
//	for (int i = 1; i <= n; i++) op[i] = op[i - 1] ^ a[i];
//	f[n + 1][m + 1] = 1;
//	for (int i = n; i > 3; i--) {
//		for (int j = m; j > 3; j--) {
//			for (int k = i + 1; k <= n + 1; k += 3) {
//				if ((op[k - 1] ^ op[i - 1]) == b[j]) f[i][j] = 1, pre[i][j] = k;
//			}
//		}
//	}
//	if (!f[4][4]) puts("No");
//	
//}

void work() {
	scanf("%d %d", &n, &m);
	for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
	for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
	if (n <= 16 && m <= 16) return Sub1();
	else if (m == 1) return Sub2();
//	else return Sub3();
	else puts("No");
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d %d", &C, &T);
	while (T--) work();
	return 0;
}
