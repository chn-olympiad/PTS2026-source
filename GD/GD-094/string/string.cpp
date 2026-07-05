#include <bits/stdc++.h>
using namespace std;

const int MAXN = 15 + 5;

int C, T, n, k, len;
int s[MAXN], t[MAXN];
bool flag;

void dfs(int d) {
	if (flag) return;
	if (d > len) {
//		printf("check : ");
//		for (int i = 1; i <= len; i++) printf("%d", t[i]);
//		printf("\n");
		bool Check = false;
		for (int i = 1; i + n - 1 <= len; i++) {
			bool check = true;
			for (int j = 1; j <= n; j++)
				if (s[j] != t[i + j - 1]) {
					check = false;
					break;
				}
			if (check == true) {
				Check = true;
				break;
			}
		}
		if (!Check) return;
//		for (int i = 1; i <= len; i++) printf("%d", t[i]);
//		printf(":\n");
		int cnt = 0;
		for (int i = 1; i <= len; i++) {
			for (int j = 1; i + j - 1 <= len; j++) {
				if (j == n && s[j] <= t[i + j - 1]) break;
				if (s[j] < t[i + j - 1]) break;
				if (s[j] > t[i + j - 1]) {
					cnt += len - i - j + 2;
					break;
				}
				cnt++;
			}
		}
//		printf("cnt = %d\n\n", cnt);
		if (cnt == k) {
			flag = true;
			for (int i = 1; i <= len; i++) printf("%d", t[i]);
			printf("\n");
		}
		return;
	}
	t[d] = 0;
	dfs(d + 1);
	t[d] = 1;
	dfs(d + 1);
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &C, &T);
	while (T--) {
		scanf("%d%d", &n, &k);
		for (int i = 1; i <= n; i++) scanf(" %1d", &s[i]);
		flag = false;
		for (len = n; len <= 15; len++) {
			dfs(1);
			if (flag == true) break;
		}
		if (!flag) printf("Impossible\n");
	}
	return 0;
}

